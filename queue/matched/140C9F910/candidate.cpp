// Clears a circular doubly linked list: resets the head to empty, then destroys and frees every old node.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Value_140C9F910
{
    char aData[0x8];
};

void sub_0000000140C9F980(Value_140C9F910* pValue);   // 0x0000000140C9F980

struct Node_140C9F910
{
    Node_140C9F910* pPrev;                  // 0x00
    Node_140C9F910* pNext;                  // 0x08
    Value_140C9F910 tValue;                 // 0x10
};

struct List_140C9F910
{
    Node_140C9F910* pPrev;                  // 0x00
    Node_140C9F910* pNext;                  // 0x08
    unsigned long long nSize;               // 0x10
};

// 0x0000000140C9F910
void sub_0000000140C9F910(List_140C9F910* pList)
{
    Node_140C9F910* pHead = (Node_140C9F910*)pList;
    Node_140C9F910* pNode = pList->pNext;
    pList->pNext = pHead;
    pList->pPrev = pHead;
    pList->nSize = 0;
    while (pNode != pHead)
    {
        Node_140C9F910* pNext = pNode->pNext;
        sub_0000000140C9F980(&pNode->tValue);
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
