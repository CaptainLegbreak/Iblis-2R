struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_000000014098C520Strc;
void sub_000000014098C520(sub_000000014098C520Strc* p);   // 0x000000014098C520

struct Node_14088B490
{
    Node_14088B490* pPrev;                  // 0x00
    Node_14088B490* pNext;                  // 0x08
    char _unk0x10[0x08];                    // 0x10
    sub_000000014098C520Strc* pShared;      // 0x18
};

// A circular list whose head is its own sentinel.
struct List_14088B490
{
    Node_14088B490* pPrev;                  // 0x00
    Node_14088B490* pNext;                  // 0x08
    unsigned long long nSize;               // 0x10
};

// Empties the list: unlinks every node at once, then drops each node's shared reference and frees the node.
// 0x000000014088B490
void sub_000000014088B490(List_14088B490* pList)
{
    Node_14088B490* pSentinel = reinterpret_cast<Node_14088B490*>(pList);
    Node_14088B490* pNode = pList->pNext;
    pList->pNext = pSentinel;
    pList->pPrev = pSentinel;
    pList->nSize = 0;
    while (pNode != pSentinel)
    {
        Node_14088B490* pNext = pNode->pNext;
        if (pNode->pShared)
            sub_000000014098C520(pNode->pShared);
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
