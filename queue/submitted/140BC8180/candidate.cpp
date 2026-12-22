struct ListLink_140BC8180
{
    ListLink_140BC8180* pNext;              // 0x00
    ListLink_140BC8180* pPrev;              // 0x08
    char unk0x10[0x20 - 0x10];
    unsigned int nPriority;                 // 0x20
};

struct List_140BC8180
{
    char unk0x00[0x18];
    ListLink_140BC8180 tHead;               // 0x18
    char unk0x40[0x88 - 0x40];
    int nFree;                              // 0x88
    int nUsed;                              // 0x8C
};

__forceinline void Relink(ListLink_140BC8180* pLink, ListLink_140BC8180* pHead)
{
    pLink->pPrev->pNext = pLink->pNext;
    pLink->pNext->pPrev = pLink->pPrev;
    pLink->pPrev = pLink;
    pLink->pNext = pLink;
    pLink->pPrev = pHead->pPrev;
    pLink->pNext = pHead;
    pHead->pPrev = pLink;
    pLink->pPrev->pNext = pLink;
}

ListLink_140BC8180* sub_0000000140BC8210(void* pList, char* pObject);   // 0x0000000140BC8210

// Takes pObject's link out of the free set and, when it is urgent or ranks before the first queued link, queues it last.
// 0x0000000140BC8180
void sub_0000000140BC8180(void* pList, char* pObject)
{
    List_140BC8180* pThis = (List_140BC8180*)pList;
    ListLink_140BC8180* pLink = sub_0000000140BC8210(pList, pObject);
    ++pThis->nUsed;
    --pThis->nFree;
    if (!pLink)
    {
        return;
    }

    ListLink_140BC8180* pHead = &pThis->tHead;
    if (pLink->nPriority == 1)
    {
        Relink(pLink, pHead);
        return;
    }
    auto vVal = pHead->pNext;
    ListLink_140BC8180* pFirst = vVal == pHead ? nullptr : vVal;
    if (pFirst && pLink != pFirst && pLink->nPriority < pFirst->nPriority)
    {
        Relink(pLink, pHead);
    }
}
