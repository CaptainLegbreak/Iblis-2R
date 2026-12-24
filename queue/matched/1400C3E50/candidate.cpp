struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Node_1400C3E50
{
    Node_1400C3E50* pPrev;   // 0x00
    Node_1400C3E50* pNext;   // 0x08
};

struct List_1400C3E50
{
    Node_1400C3E50* pPrev;   // 0x00
    Node_1400C3E50* pNext;   // 0x08
    long long nCount;        // 0x10
};

// Empties the circular list: resets the head to point at itself and frees every node.
// 0x00000001400C3E50
void sub_00000001400C3E50(List_1400C3E50* pList)
{
    Node_1400C3E50* pNode = pList->pNext;
    pList->pNext = (Node_1400C3E50*)pList;
    pList->pPrev = (Node_1400C3E50*)pList;
    pList->nCount = 0;
    while (pNode != (Node_1400C3E50*)pList)
    {
        Node_1400C3E50* pNext = pNode->pNext;
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
