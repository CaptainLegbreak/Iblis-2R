// Clears a circular doubly linked list: resets the head to empty, then destroys and frees every old node.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owner_140C23EB0
{
    char aData[0x8];
};

void sub_0000000140C23EB0(Owner_140C23EB0* pThis);   // 0x0000000140C23EB0

struct Node_140C23E40
{
    Node_140C23E40* pPrev;                  // 0x00
    Node_140C23E40* pNext;                  // 0x08
    Owner_140C23EB0 tValue;                 // 0x10
};

struct List_140C23E40
{
    Node_140C23E40* pPrev;                  // 0x00
    Node_140C23E40* pNext;                  // 0x08
    unsigned long long nSize;               // 0x10
};

// 0x0000000140C23E40
void sub_0000000140C23E40(List_140C23E40* pList)
{
    Node_140C23E40* pHead = (Node_140C23E40*)pList;
    Node_140C23E40* pNode = pList->pNext;
    pList->pNext = pHead;
    pList->pPrev = pHead;
    pList->nSize = 0;
    while (pNode != pHead)
    {
        Node_140C23E40* pNext = pNode->pNext;
        sub_0000000140C23EB0(&pNode->tValue);
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
