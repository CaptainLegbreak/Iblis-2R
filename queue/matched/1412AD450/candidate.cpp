struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owner_1412AD9A0;
void sub_00000001412AD9A0(Owner_1412AD9A0* pThis);   // 0x00000001412AD9A0

struct Node_1412AD450
{
    Node_1412AD450* pNext;          // 0x00
    char aValue[1];                 // 0x08, destroyed by 0x1412AD9A0
};

struct Table_1412AD450
{
    void* p00;                      // 0x00
    void* p08;                      // 0x08
    void* p10;                      // 0x10
    unsigned long long nBuckets;    // 0x18
    Node_1412AD450** ppBuckets;     // 0x20
    unsigned long long nCount;      // 0x28
};

// Clears +8, then empties the table: destroys and frees every node and clears the buckets (the array stays).
// 0x00000001412AD450
void sub_00000001412AD450(Table_1412AD450* pThis)
{
    pThis->p08 = nullptr;
    if (pThis->ppBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBuckets; ++i)
        {
            Node_1412AD450* pNode = pThis->ppBuckets[i];
            while (pNode)
            {
                Node_1412AD450* pNext = pNode->pNext;
                sub_00000001412AD9A0(reinterpret_cast<Owner_1412AD9A0*>(pNode->aValue));
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
            pThis->ppBuckets[i] = nullptr;
        }
    }
    pThis->nCount = 0;
}
