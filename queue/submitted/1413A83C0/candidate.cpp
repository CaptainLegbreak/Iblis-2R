struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_1413A83C0(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Record_13A7D40;
void sub_00000001413A7D40(Record_13A7D40** owner);   // 0x00000001413A7D40

struct Node_1413A83C0
{
    Node_1413A83C0* pNext;                  // 0x00
    char aPad08[0x10 - 8];
    char aValue[1];                   // 0x10, destroyed by 0x1413A7D40
};

struct Table_1413A83C0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1413A83C0** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x00000001413A83C0
void sub_00000001413A83C0(Table_1413A83C0* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_1413A83C0* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_1413A83C0* pNext = pNode->pNext;
            sub_00000001413A7D40((Record_13A7D40**)pNode->aValue);
            FreeMemory_1413A83C0(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_1413A83C0(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
