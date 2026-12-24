// Intrusive list whose head is the list object itself; merge moves the other list's nodes in by a float key.
struct Link_140CA24F0
{
    Link_140CA24F0* pPrev;                  // 0x00
    Link_140CA24F0* pNext;                  // 0x08
};

struct Node_140CA24F0 : Link_140CA24F0
{
    void* p10;                              // 0x10
    float fKey;                             // 0x18
};

// Moves [pFirst, pLast) in front of pBefore.
static inline void Splice_140CA24F0(Link_140CA24F0* pBefore, Link_140CA24F0* pFirst, Link_140CA24F0* pLast)
{
    pFirst->pPrev->pNext = pLast;
    pLast->pPrev->pNext = pBefore;
    pBefore->pPrev->pNext = pFirst;
    Link_140CA24F0* pOldPrev = pBefore->pPrev;
    pBefore->pPrev = pLast->pPrev;
    pLast->pPrev = pFirst->pPrev;
    pFirst->pPrev = pOldPrev;
}

struct List_140CA24F0 : Link_140CA24F0
{
    unsigned long long nSize;               // 0x10

    void Merge(List_140CA24F0* pOther);
};

// Merges pOther into this list, both ordered by ascending key.
// 0x0000000140CA24F0
void List_140CA24F0::Merge(List_140CA24F0* pOther)
{
    if (pOther == this)
        return;
    Link_140CA24F0* pThis = pNext;
    Link_140CA24F0* pThat = pOther->pNext;
    while (pThis != this)
    {
        if (pThat == pOther)
            return;
        if (static_cast<Node_140CA24F0*>(pThis)->fKey > static_cast<Node_140CA24F0*>(pThat)->fKey)
        {
            Link_140CA24F0* pAfter = pThat->pNext;
            ++nSize;
            --pOther->nSize;
            Splice_140CA24F0(pThis, pThat, pAfter);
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
        Splice_140CA24F0(this, pThat, pOther);
    }
}
