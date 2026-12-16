struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

struct ListNode_140661A20
{
    ListNode_140661A20* pPrev;   // 0x00
    ListNode_140661A20* pNext;   // 0x08
    unsigned long long nKey;     // 0x10
    Buffer tValue;               // 0x18
};

struct List_140661A20
{
    ListNode_140661A20* pPrev;   // 0x00
    ListNode_140661A20* pNext;   // 0x08
    unsigned long long nCount;   // 0x10
};

// 0x0000000140661A20
void sub_0000000140661A20(List_140661A20* pList)
{
    ListNode_140661A20* pNode = pList->pNext;
    pList->pNext = (ListNode_140661A20*)pList;
    pList->pPrev = (ListNode_140661A20*)pList;
    pList->nCount = 0;
    while (pNode != (ListNode_140661A20*)pList)
    {
        ListNode_140661A20* pNext = pNode->pNext;
        if (pNode->tValue.nCapacity >= 0)
        {
            void* pMemory = pNode->tValue.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
