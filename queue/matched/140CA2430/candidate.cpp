// Intrusive list whose head is the list object itself; merge moves the other list's nodes in by a float key compared
// as whole numbers.
struct Link_140CA2430
{
    Link_140CA2430* pPrev;                  // 0x00
    Link_140CA2430* pNext;                  // 0x08
};

struct Node_140CA2430 : Link_140CA2430
{
    void* p10;                              // 0x10
    char unk0x18[0x20 - 0x18];
    float fKey;                             // 0x20
};

// Moves [pFirst, pLast) in front of pBefore.
static inline void Splice_140CA2430(Link_140CA2430* pBefore, Link_140CA2430* pFirst, Link_140CA2430* pLast)
{
    pFirst->pPrev->pNext = pLast;
    pLast->pPrev->pNext = pBefore;
    pBefore->pPrev->pNext = pFirst;
    Link_140CA2430* pOldPrev = pBefore->pPrev;
    pBefore->pPrev = pLast->pPrev;
    pLast->pPrev = pFirst->pPrev;
    pFirst->pPrev = pOldPrev;
}

struct List_140CA2430 : Link_140CA2430
{
    unsigned long long nSize;               // 0x10

    void Merge(List_140CA2430* pOther);
};

// Merges pOther into this list, both ordered by ascending whole-number key.
// 0x0000000140CA2430
void List_140CA2430::Merge(List_140CA2430* pOther)
{
    if (pOther == this)
        return;
    Link_140CA2430* pThis = pNext;
    Link_140CA2430* pThat = pOther->pNext;
    while (pThis != this)
    {
        if (pThat == pOther)
            return;
        if ((int)static_cast<Node_140CA2430*>(pThat)->fKey < (int)static_cast<Node_140CA2430*>(pThis)->fKey)
        {
            Link_140CA2430* pAfter = pThat->pNext;
            ++nSize;
            --pOther->nSize;
            Splice_140CA2430(pThis, pThat, pAfter);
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
        Splice_140CA2430(this, pThat, pOther);
    }
}
