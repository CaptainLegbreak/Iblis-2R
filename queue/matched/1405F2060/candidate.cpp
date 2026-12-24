struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

struct ListNode_1405F2060
{
    ListNode_1405F2060* pPrev;   // 0x00
    ListNode_1405F2060* pNext;   // 0x08
    unsigned long long nKey;     // 0x10
    Buffer tValue;               // 0x18
};

struct List_1405F2060
{
    ListNode_1405F2060* pPrev;   // 0x00
    ListNode_1405F2060* pNext;   // 0x08
    unsigned long long nCount;   // 0x10
};

// 0x00000001405F2060
void sub_00000001405F2060(List_1405F2060* pList)
{
    ListNode_1405F2060* pNode = pList->pNext;
    pList->pNext = (ListNode_1405F2060*)pList;
    pList->pPrev = (ListNode_1405F2060*)pList;
    pList->nCount = 0;
    while (pNode != (ListNode_1405F2060*)pList)
    {
        ListNode_1405F2060* pNext = pNode->pNext;
        if (pNode->tValue.nCapacity >= 0)
        {
            void* pMemory = pNode->tValue.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
