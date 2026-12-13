// 0x0000000140C9F8A0  lane 2r-djd1
// Clears a circular doubly linked list with its head node inline: unlinks every node at once, then destroys each
// node's value and gives the node back to the allocator.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140538710 { char aData[0xC8]; };
void sub_0000000140539A60(Element_140538710* pElement);   // 0x0000000140539A60

struct Node_140C9F8A0
{
    Node_140C9F8A0* pPrev;                  // 0x00
    Node_140C9F8A0* pNext;                  // 0x08
    Element_140538710 tValue;               // 0x10
};

struct List_140C9F8A0
{
    Node_140C9F8A0* pPrev;                  // 0x00
    Node_140C9F8A0* pNext;                  // 0x08
    unsigned long long nSize;               // 0x10
};

// 0x0000000140C9F8A0
void sub_0000000140C9F8A0(List_140C9F8A0* pList)
{
    Node_140C9F8A0* pNode = pList->pNext;
    Node_140C9F8A0* pHead = reinterpret_cast<Node_140C9F8A0*>(pList);
    pList->pNext = pHead;
    pList->pPrev = pHead;
    pList->nSize = 0;
    while (pNode != pHead)
    {
        Node_140C9F8A0* pNext = pNode->pNext;
        sub_0000000140539A60(&pNode->tValue);
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
