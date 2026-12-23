// 0x000000014064E750  lane 2r-djd1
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

struct Object_000000014064D9E0;
void sub_000000014064D9E0(Object_000000014064D9E0* pThis);   // 0x000000014064D9E0

struct Node_14064E750
{
    Node_14064E750* pPrev;                  // 0x00
    Node_14064E750* pNext;                  // 0x08
    unsigned char aValue[0x10];             // 0x10
};

struct List_14064E750
{
    Node_14064E750* pPrev;                  // 0x00
    Node_14064E750* pNext;                  // 0x08
    unsigned long long nSize;               // 0x10
};

// 0x000000014064E750
void sub_000000014064E750(List_14064E750* pList)
{
    Node_14064E750* pNode = pList->pNext;
    Node_14064E750* pHead = reinterpret_cast<Node_14064E750*>(pList);
    pList->pNext = pHead;
    pList->pPrev = pHead;
    pList->nSize = 0;
    while (pNode != pHead)
    {
        Node_14064E750* pNext = pNode->pNext;
        sub_000000014064D9E0((Object_000000014064D9E0*)pNode->aValue);
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
