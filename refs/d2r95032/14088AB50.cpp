struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_000000014088AB50_Node
{
    sub_000000014088AB50_Node* pPrev;
    sub_000000014088AB50_Node* pNext;
};

struct sub_000000014088AB50_List
{
    sub_000000014088AB50_Node tHead;
    unsigned long long nSize;
};

// Empties the list and frees every node.
// 0x000000014088AB50
void sub_000000014088AB50(sub_000000014088AB50_List* pList)
{
    sub_000000014088AB50_Node* pNode = pList->tHead.pNext;
    pList->tHead.pNext = &pList->tHead;
    pList->tHead.pPrev = &pList->tHead;
    pList->nSize = 0;
    while (pNode != &pList->tHead)
    {
        sub_000000014088AB50_Node* pNext = pNode->pNext;
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
