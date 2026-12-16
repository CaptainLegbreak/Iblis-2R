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

struct ListNode_14005ECB0
{
    ListNode_14005ECB0* pPrev;   // 0x00
    ListNode_14005ECB0* pNext;   // 0x08
    Buffer tValue;               // 0x10
};

struct List_14005ECB0
{
    ListNode_14005ECB0* pPrev;   // 0x00
    ListNode_14005ECB0* pNext;   // 0x08
    unsigned long long nCount;   // 0x10
};

// 0x000000014005ECB0
void sub_000000014005ECB0(List_14005ECB0* pList)
{
    ListNode_14005ECB0* pNode = pList->pNext;
    pList->pNext = (ListNode_14005ECB0*)pList;
    pList->pPrev = (ListNode_14005ECB0*)pList;
    pList->nCount = 0;
    while (pNode != (ListNode_14005ECB0*)pList)
    {
        ListNode_14005ECB0* pNext = pNode->pNext;
        if (pNode->tValue.nCapacity >= 0)
        {
            void* pMemory = pNode->tValue.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
