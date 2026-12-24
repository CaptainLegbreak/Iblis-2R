// iblis: std:c++17
// Sorts a circular list whose head is the list object itself by ascending key: nodes are
// taken off one at a time and merged into bins that hold 1, 2, 4, ... nodes, as the standard library's list sort does.
struct Link_140CA1ED0
{
    Link_140CA1ED0* pPrev;                  // 0x00
    Link_140CA1ED0* pNext;                  // 0x08
};

struct Node_140CA1ED0 : Link_140CA1ED0
{
    int an10[2];                            // 0x10
    float fKey;                             // 0x18
};

struct List_140CA1ED0;
struct List_1400C3CE0;
struct List_1400C3E50;
List_1400C3CE0* sub_00000001400C3CE0(List_1400C3CE0* pList);   // 0x00000001400C3CE0
void sub_00000001400C3CD0(List_1400C3E50* pList);   // 0x00000001400C3CD0
// iblis: differs it frees the nodes of the list in rcx, which its definition passes on to 0x1400C3E50 without naming
void sub_00000001400C3E50(List_1400C3E50* pList);   // 0x00000001400C3E50

struct Iterator_140CA1ED0
{
    Link_140CA1ED0* pLink;                 // 0x00
};

template<class T>
__forceinline void Swap(T& tFirst, T& tSecond)
{
    T tOld = tFirst;
    tFirst = tSecond;
    tSecond = tOld;
}

// Moves [pFirst, pLast) in front of pBefore.
__forceinline void Splice_140CA1ED0(Link_140CA1ED0* pBefore, Link_140CA1ED0* pFirst, Link_140CA1ED0* pLast)
{
    pFirst->pPrev->pNext = pLast;
    pLast->pPrev->pNext = pBefore;
    pBefore->pPrev->pNext = pFirst;
    Link_140CA1ED0* pOldPrev = pBefore->pPrev;
    pBefore->pPrev = pLast->pPrev;
    pLast->pPrev = pFirst->pPrev;
    pFirst->pPrev = pOldPrev;
}

struct List_140CA1ED0 : Link_140CA1ED0
{
    unsigned long long nSize;               // 0x10

    // Moves another list's nodes in front of a position.
    __forceinline void MoveIn(Iterator_140CA1ED0 tBefore, List_140CA1ED0* pOther)
    {
        const unsigned long long nCount = pOther->nSize;
        if (nCount)
        {
            nSize += nCount;
            Link_140CA1ED0* pFirst = pOther->pNext;
            pOther->nSize = 0;
            Splice_140CA1ED0(tBefore.pLink, pFirst, pOther);
        }
    }
    void Merge(List_140CA1ED0* pOther);     // 0x0000000140CA24F0
    __forceinline void Reset()
    {
        pPrev = this;
        pNext = this;
        nSize = 0;
    }
    __forceinline void MergeHere(List_140CA1ED0* pOther)
    {
        if (pOther == this)
            return;
        Link_140CA1ED0* pThis = pNext;
        Link_140CA1ED0* pThat = pOther->pNext;
        while (pThis != this)
        {
            if (pThat == pOther)
                return;
            if (static_cast<Node_140CA1ED0*>(pThis)->fKey > static_cast<Node_140CA1ED0*>(pThat)->fKey)
            {
                Link_140CA1ED0* pAfter = pThat->pNext;
                ++nSize;
                --pOther->nSize;
                Splice_140CA1ED0(pThis, pThat, pAfter);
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
            Splice_140CA1ED0(this, pThat, pOther);
        }
    }
    // Points the neighbours at this head again, after a swap.
    __forceinline void Relink()
    {
        if (nSize == 0)
        {
            pNext = this;
            pPrev = this;
        }
        else
        {
            pNext->pPrev = this;
            pPrev->pNext = this;
        }
    }
    __forceinline void SwapWith(List_140CA1ED0* pOther)
    {
        Swap(static_cast<Link_140CA1ED0&>(*this), static_cast<Link_140CA1ED0&>(*pOther));
        Swap(nSize, pOther->nSize);
        Relink();
        pOther->Relink();
    }
    // Moves the first node of a list in front of this list's first.
    __forceinline void TakeFirst(List_140CA1ED0* pOther)
    {
        Link_140CA1ED0* pFirst = pOther->pNext;
        Link_140CA1ED0* pLast = pFirst->pNext;
        Link_140CA1ED0* pBefore = pNext;
        ++nSize;
        --pOther->nSize;
        Splice_140CA1ED0(pBefore, pFirst, pLast);
    }
    void Sort();
};

struct Sorted_140CA1ED0 : List_140CA1ED0
{
    __forceinline Sorted_140CA1ED0() { sub_00000001400C3CE0(reinterpret_cast<List_1400C3CE0*>(this)); }
    __forceinline ~Sorted_140CA1ED0() { sub_00000001400C3CD0(reinterpret_cast<List_1400C3E50*>(this)); }
};

struct Carry_140CA1ED0 : List_140CA1ED0
{
    __forceinline Carry_140CA1ED0() { Reset(); }
    __forceinline ~Carry_140CA1ED0() { sub_00000001400C3E50(reinterpret_cast<List_1400C3E50*>(this)); }
};

// 0x0000000140CA1ED0
void List_140CA1ED0::Sort()
{
    if (nSize < 2)
        return;
    Carry_140CA1ED0 tCarry;
    Sorted_140CA1ED0 aBins[64];
    unsigned long long nUsed = 1;
    while (nSize)
    {
        tCarry.TakeFirst(this);
        unsigned long long nBin = 0;
        for (; nBin < nUsed && aBins[nBin].nSize; ++nBin)
        {
            aBins[nBin].MergeHere(&tCarry);
            aBins[nBin].SwapWith(&tCarry);
        }
        aBins[nBin].SwapWith(&tCarry);
        if (nBin == nUsed)
            ++nUsed;
    }
    for (unsigned long long nBin = 1; nBin < nUsed; ++nBin)
        aBins[nBin].Merge(&aBins[nBin - 1]);
    MoveIn(Iterator_140CA1ED0{ pNext }, &aBins[nUsed - 1]);
}
