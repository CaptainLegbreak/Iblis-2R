struct ListLink_140B4DDE0
{
    ListLink_140B4DDE0* pNext;              // 0x00
    ListLink_140B4DDE0* pPrev;              // 0x08
    char unk0x10[0x20 - 0x10];
    unsigned int nPriority;                 // 0x20
};

struct List_140B4DDE0
{
    char unk0x00[0x18];
    ListLink_140B4DDE0 tHead;               // 0x18
    char unk0x40[0x88 - 0x40];
    int nFree;                              // 0x88
    int nUsed;                              // 0x8C
};

__forceinline void Relink(ListLink_140B4DDE0* pLink, ListLink_140B4DDE0* pHead)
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

ListLink_140B4DDE0* sub_0000000140B4DE70(void* pList, char* pObject);   // 0x0000000140B4DE70

// Takes pObject's link out of the free set and, when it is urgent or ranks before the first queued link, queues it last.
// 0x0000000140B4DDE0
void sub_0000000140B4DDE0(void* pList, char* pObject)
{
    List_140B4DDE0* pThis = (List_140B4DDE0*)pList;
    ListLink_140B4DDE0* pLink = sub_0000000140B4DE70(pList, pObject);
    ++pThis->nUsed;
    --pThis->nFree;
    if (!pLink)
    {
        return;
    }

    ListLink_140B4DDE0* pHead = &pThis->tHead;
    if (pLink->nPriority == 1)
    {
        Relink(pLink, pHead);
        return;
    }
    auto vVal = pHead->pNext;
    ListLink_140B4DDE0* pFirst = vVal == pHead ? nullptr : vVal;
    if (pFirst && pLink != pFirst && pLink->nPriority < pFirst->nPriority)
    {
        Relink(pLink, pHead);
    }
}
