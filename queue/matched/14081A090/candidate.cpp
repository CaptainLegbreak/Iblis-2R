struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct sub_0000000140919980Strc;
void sub_0000000140919980(sub_0000000140919980Strc* p);   // 0x0000000140919980

struct Node_14081A090
{
    Node_14081A090* pPrev;                  // 0x00
    Node_14081A090* pNext;                  // 0x08
    char _unk0x10[0x08];                    // 0x10
    sub_0000000140919980Strc* pShared;      // 0x18
};

// A circular list whose head is its own sentinel.
struct List_14081A090
{
    Node_14081A090* pPrev;                  // 0x00
    Node_14081A090* pNext;                  // 0x08
    unsigned long long nSize;               // 0x10
};

// Empties the list: unlinks every node at once, then drops each node's shared reference and frees the node.
// 0x000000014081A090
void sub_000000014081A090(List_14081A090* pList)
{
    Node_14081A090* pSentinel = reinterpret_cast<Node_14081A090*>(pList);
    Node_14081A090* pNode = pList->pNext;
    pList->pNext = pSentinel;
    pList->pPrev = pSentinel;
    pList->nSize = 0;
    while (pNode != pSentinel)
    {
        Node_14081A090* pNext = pNode->pNext;
        if (pNode->pShared)
            sub_0000000140919980(pNode->pShared);
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
