struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Owner_141334470;
void sub_0000000141334470(Owner_141334470* pThis);   // 0x0000000141334470

struct Node_141333F20
{
    Node_141333F20* pNext;          // 0x00
    char aValue[1];                 // 0x08, destroyed by 0x141334470
};

struct Table_141333F20
{
    void* p00;                      // 0x00
    void* p08;                      // 0x08
    void* p10;                      // 0x10
    unsigned long long nBuckets;    // 0x18
    Node_141333F20** ppBuckets;     // 0x20
    unsigned long long nCount;      // 0x28
};

// Clears +8, then empties the table: destroys and frees every node and clears the buckets (the array stays).
// 0x0000000141333F20
void sub_0000000141333F20(Table_141333F20* pThis)
{
    pThis->p08 = nullptr;
    if (pThis->ppBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBuckets; ++i)
        {
            Node_141333F20* pNode = pThis->ppBuckets[i];
            while (pNode)
            {
                Node_141333F20* pNext = pNode->pNext;
                sub_0000000141334470(reinterpret_cast<Owner_141334470*>(pNode->aValue));
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            pThis->ppBuckets[i] = nullptr;
        }
    }
    pThis->nCount = 0;
}
