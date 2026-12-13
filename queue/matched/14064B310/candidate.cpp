// Unlinks the first node holding the key from a singly linked list and frees it.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Node_14064B310
{
    void* pKey;                                 // 0x00
    Node_14064B310* pNext;                      // 0x08
};

struct List_14064B310
{
    Node_14064B310* pHead;                      // 0x00
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// 0x000000014064B310
void sub_000000014064B310(List_14064B310* pList, void* pKey)
{
    Node_14064B310* pHead = pList->pHead;
    Node_14064B310* pPrev = nullptr;
    for (Node_14064B310* pNode = pHead; pNode; pNode = pNode->pNext)
    {
        if (pNode->pKey == pKey)
        {
            if (pHead == pNode)
                pList->pHead = pNode->pNext;
            if (pPrev)
                pPrev->pNext = pNode->pNext;
            sub_0000000140BB4BD0()->Free(pNode);
            return;
        }
        pPrev = pNode;
    }
}
