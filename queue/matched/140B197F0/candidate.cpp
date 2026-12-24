struct Node_140B197F0
{
    void* pValue;                           // 0x00
    Node_140B197F0* pNext;                  // 0x08
    Node_140B197F0* pPrev;                  // 0x10
};

struct List_140B197F0
{
    Node_140B197F0* pLast;                  // 0x00
    Node_140B197F0* pFirst;                 // 0x08
    void* p10;                              // 0x10
    unsigned long long nCount;              // 0x18
};

// Links a node holding the value in front of the given node (at the end when there is none).
// 0x0000000140B197F0
void sub_0000000140B197F0(List_140B197F0* pList, Node_140B197F0* pBefore, void* pValue, Node_140B197F0* pNode)
{
    pNode->pValue = pValue;
    if (!pList->nCount)
    {
        pList->pLast = pNode;
        pNode->pNext = 0;
        pList->pLast->pPrev = 0;
        pList->nCount++;
        pList->pFirst = pNode;
        return;
    }
    pNode->pPrev = pBefore ? pBefore->pPrev : pList->pLast;
    pNode->pNext = pBefore;
    if (pBefore)
    {
        if (pBefore->pPrev)
            pBefore->pPrev->pNext = pNode;
        else
            pList->pFirst = pNode;
        pBefore->pPrev = pNode;
        pList->nCount++;
    }
    else
    {
        pList->pLast->pNext = pNode;
        pList->nCount++;
        pList->pLast = pNode;
    }
}
