// 0x0000000140C23DD0  lane 2r-djd1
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_140C21930 { char aData[0xC8]; };
void sub_00000001404CB1C0(Object_140C21930* pElement);   // 0x00000001404CB1C0

struct Node_140C23DD0
{
    Node_140C23DD0* pPrev;                  // 0x00
    Node_140C23DD0* pNext;                  // 0x08
    Object_140C21930 tValue;               // 0x10
};

struct List_140C23DD0
{
    Node_140C23DD0* pPrev;                  // 0x00
    Node_140C23DD0* pNext;                  // 0x08
    unsigned long long nSize;               // 0x10
};

// 0x0000000140C23DD0
void sub_0000000140C23DD0(List_140C23DD0* pList)
{
    Node_140C23DD0* pNode = pList->pNext;
    Node_140C23DD0* pHead = reinterpret_cast<Node_140C23DD0*>(pList);
    pList->pNext = pHead;
    pList->pPrev = pHead;
    pList->nSize = 0;
    while (pNode != pHead)
    {
        Node_140C23DD0* pNext = pNode->pNext;
        sub_00000001404CB1C0(&pNode->tValue);
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
