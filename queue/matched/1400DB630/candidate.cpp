struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_1400DB630
{
    Node_1400DB630* pPrev;   // 0x00
    Node_1400DB630* pNext;   // 0x08
};

struct List_1400DB630
{
    Node_1400DB630* pPrev;   // 0x00
    Node_1400DB630* pNext;   // 0x08
    long long nCount;        // 0x10
};

// Empties the circular list: resets the head to point at itself and frees every node.
// 0x00000001400DB630
void sub_00000001400DB630(List_1400DB630* pList)
{
    Node_1400DB630* pNode = pList->pNext;
    pList->pNext = (Node_1400DB630*)pList;
    pList->pPrev = (Node_1400DB630*)pList;
    pList->nCount = 0;
    while (pNode != (Node_1400DB630*)pList)
    {
        Node_1400DB630* pNext = pNode->pNext;
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
