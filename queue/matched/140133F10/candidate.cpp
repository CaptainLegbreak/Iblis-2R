// Intrusive list whose head is the list object itself; merge moves the other list's nodes in by a float key.
struct Link_140133F10
{
    Link_140133F10* pPrev;                  // 0x00
    Link_140133F10* pNext;                  // 0x08
};

struct Node_140133F10 : Link_140133F10
{
    int n10;                                // 0x10
    float fKey;                             // 0x14
};

// Moves [pFirst, pLast) in front of pBefore.
static inline void Splice_140133F10(Link_140133F10* pBefore, Link_140133F10* pFirst, Link_140133F10* pLast)
{
    pFirst->pPrev->pNext = pLast;
    pLast->pPrev->pNext = pBefore;
    pBefore->pPrev->pNext = pFirst;
    Link_140133F10* pOldPrev = pBefore->pPrev;
    pBefore->pPrev = pLast->pPrev;
    pLast->pPrev = pFirst->pPrev;
    pFirst->pPrev = pOldPrev;
}

struct List_140133F10 : Link_140133F10
{
    unsigned long long nSize;               // 0x10

    void Merge(List_140133F10* pOther);
};

// Merges pOther into this list, both ordered by descending key.
// 0x0000000140133F10
void List_140133F10::Merge(List_140133F10* pOther)
{
    if (pOther == this)
        return;
    Link_140133F10* pThis = pNext;
    Link_140133F10* pThat = pOther->pNext;
    while (pThis != this)
    {
        if (pThat == pOther)
            return;
        if (static_cast<Node_140133F10*>(pThat)->fKey > static_cast<Node_140133F10*>(pThis)->fKey)
        {
            Link_140133F10* pAfter = pThat->pNext;
            ++nSize;
            --pOther->nSize;
            Splice_140133F10(pThis, pThat, pAfter);
            pThat = pAfter;
        }
        else
            pThis = pThis->pNext;
    }
    if (pThat != pOther)
    {
        const unsigned long long nCount = pOther->nSize;
        nSize += nCount;
        pOther->nSize -= nCount;
        Splice_140133F10(this, pThat, pOther);
    }
}
