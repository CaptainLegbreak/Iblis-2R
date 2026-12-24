// Unlinks the first node holding the key from a singly linked list and frees it.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Node_1405DBB60
{
    void* pKey;                                 // 0x00
    Node_1405DBB60* pNext;                      // 0x08
};

struct List_1405DBB60
{
    Node_1405DBB60* pHead;                      // 0x00
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// 0x00000001405DBB60
void sub_00000001405DBB60(List_1405DBB60* pList, void* pKey)
{
    Node_1405DBB60* pHead = pList->pHead;
    Node_1405DBB60* pPrev = nullptr;
    for (Node_1405DBB60* pNode = pHead; pNode; pNode = pNode->pNext)
    {
        if (pNode->pKey == pKey)
        {
            if (pHead == pNode)
                pList->pHead = pNode->pNext;
            if (pPrev)
                pPrev->pNext = pNode->pNext;
            sub_0000000140B3AC60()->Free(pNode);
            return;
        }
        pPrev = pNode;
    }
}
