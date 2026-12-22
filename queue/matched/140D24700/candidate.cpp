// iblis: std:c++17
// Sorts a circular list whose head is the list object itself by ascending whole part of the key: nodes are
// taken off one at a time and merged into bins that hold 1, 2, 4, ... nodes, as the standard library's list sort does.
struct Link_140D24700
{
    Link_140D24700* pPrev;                  // 0x00
    Link_140D24700* pNext;                  // 0x08
};

struct Node_140D24700 : Link_140D24700
{
    int an10[4];                            // 0x10
    float fKey;                             // 0x20
};

struct List_140D24700;
struct List_1400DB4C0;
struct List_1400DB630;
List_1400DB4C0* sub_00000001400DB4C0(List_1400DB4C0* pList);   // 0x00000001400DB4C0
void sub_00000001400DB4B0(List_1400DB630* pList);   // 0x00000001400DB4B0
// iblis: differs it frees the nodes of the list in rcx, which its definition passes on to 0x1400DB630 without naming
void sub_00000001400DB630(List_1400DB630* pList);   // 0x00000001400DB630

struct Iterator_140D24700
{
    Link_140D24700* pLink;                 // 0x00
};

template<class T>
__forceinline void Swap(T& tFirst, T& tSecond)
{
    T tOld = tFirst;
    tFirst = tSecond;
    tSecond = tOld;
}

// Moves [pFirst, pLast) in front of pBefore.
__forceinline void Splice_140D24700(Link_140D24700* pBefore, Link_140D24700* pFirst, Link_140D24700* pLast)
{
    pFirst->pPrev->pNext = pLast;
    pLast->pPrev->pNext = pBefore;
    pBefore->pPrev->pNext = pFirst;
    Link_140D24700* pOldPrev = pBefore->pPrev;
    pBefore->pPrev = pLast->pPrev;
    pLast->pPrev = pFirst->pPrev;
    pFirst->pPrev = pOldPrev;
}

struct List_140D24700 : Link_140D24700
{
    unsigned long long nSize;               // 0x10

    // Moves another list's nodes in front of a position.
    __forceinline void MoveIn(Iterator_140D24700 tBefore, List_140D24700* pOther)
    {
        const unsigned long long nCount = pOther->nSize;
        if (nCount)
        {
            nSize += nCount;
            Link_140D24700* pFirst = pOther->pNext;
            pOther->nSize = 0;
            Splice_140D24700(tBefore.pLink, pFirst, pOther);
        }
    }
    void Merge(List_140D24700* pOther);     // 0x0000000140D25040
    __forceinline void Reset()
    {
        pPrev = this;
        pNext = this;
        nSize = 0;
    }
    __forceinline void MergeHere(List_140D24700* pOther)
    {
        if (pOther == this)
            return;
        Link_140D24700* pThis = pNext;
        Link_140D24700* pThat = pOther->pNext;
        while (pThis != this)
        {
            if (pThat == pOther)
                return;
            if (static_cast<int>(static_cast<Node_140D24700*>(pThat)->fKey) < static_cast<int>(static_cast<Node_140D24700*>(pThis)->fKey))
            {
                Link_140D24700* pAfter = pThat->pNext;
                ++nSize;
                --pOther->nSize;
                Splice_140D24700(pThis, pThat, pAfter);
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
            Splice_140D24700(this, pThat, pOther);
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
    __forceinline void SwapWith(List_140D24700* pOther)
    {
        Swap(static_cast<Link_140D24700&>(*this), static_cast<Link_140D24700&>(*pOther));
        Swap(nSize, pOther->nSize);
        Relink();
        pOther->Relink();
    }
    // Moves the first node of a list in front of this list's first.
    __forceinline void TakeFirst(List_140D24700* pOther)
    {
        Link_140D24700* pFirst = pOther->pNext;
        Link_140D24700* pLast = pFirst->pNext;
        Link_140D24700* pBefore = pNext;
        ++nSize;
        --pOther->nSize;
        Splice_140D24700(pBefore, pFirst, pLast);
    }
    void Sort();
};

struct Sorted_140D24700 : List_140D24700
{
    __forceinline Sorted_140D24700() { sub_00000001400DB4C0(reinterpret_cast<List_1400DB4C0*>(this)); }
    __forceinline ~Sorted_140D24700() { sub_00000001400DB4B0(reinterpret_cast<List_1400DB630*>(this)); }
};

struct Carry_140D24700 : List_140D24700
{
    __forceinline Carry_140D24700() { Reset(); }
    __forceinline ~Carry_140D24700() { sub_00000001400DB630(reinterpret_cast<List_1400DB630*>(this)); }
};

// 0x0000000140D24700
void List_140D24700::Sort()
{
    if (nSize < 2)
        return;
    Carry_140D24700 tCarry;
    Sorted_140D24700 aBins[64];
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
    MoveIn(Iterator_140D24700{ pNext }, &aBins[nUsed - 1]);
}
