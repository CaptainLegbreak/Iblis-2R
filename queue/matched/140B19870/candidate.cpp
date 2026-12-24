struct Link_140B19870
{
    void* pOwner;                               // 0x00
    Link_140B19870* pPrev;                      // 0x08
    Link_140B19870* pNext;                      // 0x10
};

struct List_140B19870
{
    Link_140B19870* pHead;                      // 0x00
    Link_140B19870* pTail;                      // 0x08
    void (*pfnRemoved)(void* pContext, void* pOwner);   // 0x10
    unsigned long long nCount;                  // 0x18
};

// Unlinks a node from the list, clears it, and reports its owner to the list's callback.
// 0x0000000140B19870
void sub_0000000140B19870(List_140B19870* pList, Link_140B19870* pLink, void* pContext)
{
    if (!pLink || !pList->nCount)
        return;
    if (pLink == pList->pHead)
    {
        pList->pHead = pLink->pNext;
        if (!pList->pHead)
            pList->pTail = 0;
        else
            pLink->pNext->pPrev = 0;
    }
    else
    {
        if (!pLink->pPrev)
            pList->pHead = pLink->pNext;
        else
            pLink->pPrev->pNext = pLink->pNext;
        if (!pLink->pNext)
            pList->pTail = pLink->pPrev;
        else
            pLink->pNext->pPrev = pLink->pPrev;
    }
    void* pOwner = pLink->pOwner;
    pLink->pOwner = 0;
    pLink->pPrev = 0;
    pLink->pNext = 0;
    --pList->nCount;
    if (pList->pfnRemoved)
        pList->pfnRemoved(pContext, pOwner);
}
