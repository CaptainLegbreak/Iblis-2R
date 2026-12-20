// Intrusive list whose head is the list object itself; merge moves the other list's nodes in by a float key.
struct Link_140D25100
{
    Link_140D25100* pPrev;                  // 0x00
    Link_140D25100* pNext;                  // 0x08
};

struct Node_140D25100 : Link_140D25100
{
    void* p10;                              // 0x10
    float fKey;                             // 0x18
};

// Moves [pFirst, pLast) in front of pBefore.
static inline void Splice_140D25100(Link_140D25100* pBefore, Link_140D25100* pFirst, Link_140D25100* pLast)
{
    pFirst->pPrev->pNext = pLast;
    pLast->pPrev->pNext = pBefore;
    pBefore->pPrev->pNext = pFirst;
    Link_140D25100* pOldPrev = pBefore->pPrev;
    pBefore->pPrev = pLast->pPrev;
    pLast->pPrev = pFirst->pPrev;
    pFirst->pPrev = pOldPrev;
}

struct List_140D25100 : Link_140D25100
{
    unsigned long long nSize;               // 0x10

    void Merge(List_140D25100* pOther);
};

// Merges pOther into this list, both ordered by ascending key.
// 0x0000000140D25100
void List_140D25100::Merge(List_140D25100* pOther)
{
    if (pOther == this)
        return;
    Link_140D25100* pThis = pNext;
    Link_140D25100* pThat = pOther->pNext;
    while (pThis != this)
    {
        if (pThat == pOther)
            return;
        if (static_cast<Node_140D25100*>(pThis)->fKey > static_cast<Node_140D25100*>(pThat)->fKey)
        {
            Link_140D25100* pAfter = pThat->pNext;
            ++nSize;
            --pOther->nSize;
            Splice_140D25100(pThis, pThat, pAfter);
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
        Splice_140D25100(this, pThat, pOther);
    }
}
