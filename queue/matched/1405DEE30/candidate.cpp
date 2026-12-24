// 0x00000001405DEE30  lane 2r-djd1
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

struct Object_00000001405DE0C0;
void sub_00000001405DE0C0(Object_00000001405DE0C0* pThis);   // 0x00000001405DE0C0

struct Node_1405DEE30
{
    Node_1405DEE30* pPrev;                  // 0x00
    Node_1405DEE30* pNext;                  // 0x08
    unsigned char aValue[0x10];             // 0x10
};

struct List_1405DEE30
{
    Node_1405DEE30* pPrev;                  // 0x00
    Node_1405DEE30* pNext;                  // 0x08
    unsigned long long nSize;               // 0x10
};

// 0x00000001405DEE30
void sub_00000001405DEE30(List_1405DEE30* pList)
{
    Node_1405DEE30* pNode = pList->pNext;
    Node_1405DEE30* pHead = reinterpret_cast<Node_1405DEE30*>(pList);
    pList->pNext = pHead;
    pList->pPrev = pHead;
    pList->nSize = 0;
    while (pNode != pHead)
    {
        Node_1405DEE30* pNext = pNode->pNext;
        sub_00000001405DE0C0((Object_00000001405DE0C0*)pNode->aValue);
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
