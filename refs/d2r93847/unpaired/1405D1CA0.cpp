// 0x00000001405D1CA0  Source/D2Game/Ai/AiPet.cpp
// D2R-only (pet AI). Heap sort of the pet AI's actions, bc::sort's fallback (from 0x1405D15E0), in libstdc++'s shape:
// make the heap bottom-up through the sift step 0x1405D1B90 ('parent = len / 2 - 1; for (;;) { ...; if (!parent)
// return; --parent; }', which gives the original's peeled first call), then pop the greatest to the end while more
// than one is left. Action layout and comparator as in 0x1405D1B90 and 0x1405D1AD0.

struct D2UnitStrc;

struct AiPetAction
{
    D2UnitStrc* pTarget;                               // +0x00
    void* p08;                                         // +0x08
    int nWeight;                                       // +0x10
    int nCost;                                         // +0x14
    int n18;                                           // +0x18
    int n1C;                                           // +0x1C
    int n20;                                           // +0x20
    unsigned char nTargetMode;                         // +0x24
    unsigned char bFixed;                              // +0x25
};

struct CompareActions
{
    bool operator()(AiPetAction tLeft, AiPetAction tRight) const
    {
        return tLeft.nWeight > tRight.nWeight;
    }
};

void sub_00000001405D1B90(AiPetAction* pFirst, long long nHole, long long nBottom, AiPetAction* pValue, CompareActions tCompare);   // 0x00000001405D1B90

// non-original: an inline copy of the sift step 0x1405D1B90 for the pop loop. The original inlines 0x1405D1B90 there
// and calls it from the make-heap loop; defining 0x1405D1B90 in the unit makes MSVC inline it at neither site.
static __forceinline void PopHeapHole(AiPetAction* pFirst, long long nHole, long long nBottom, AiPetAction* pValue, CompareActions tCompare)
{
    const long long nTop = nHole;
    long long nIndex = 2 * nHole + 2;
    for (; nIndex < nBottom; nIndex = 2 * nIndex + 2)
    {
        if (tCompare(pFirst[nIndex], pFirst[nIndex - 1]))
            --nIndex;
        pFirst[nHole] = pFirst[nIndex];
        nHole = nIndex;
    }

    if (nIndex == nBottom)
    {
        pFirst[nHole] = pFirst[nIndex - 1];
        nHole = nIndex - 1;
    }

    for (nIndex = (nHole - 1) >> 1; nHole > nTop && tCompare(pFirst[nIndex], *pValue); nIndex = (nHole - 1) >> 1)
    {
        pFirst[nHole] = pFirst[nIndex];
        nHole = nIndex;
    }
    pFirst[nHole] = *pValue;
}

static __forceinline void MakeHeap(AiPetAction* pFirst, AiPetAction* pLast, CompareActions tCompare)
{
    if (pLast - pFirst < 2)
        return;

    const long long nCount = pLast - pFirst;
    long long nParent = (nCount >> 1) - 1;
    for (;;)
    {
        AiPetAction tValue = pFirst[nParent];
        sub_00000001405D1B90(pFirst, nParent, nCount, &tValue, tCompare);
        if (nParent == 0)
            return;
        --nParent;
    }
}

static __forceinline void SortHeap(AiPetAction* pFirst, AiPetAction* pLast, CompareActions tCompare)
{
    while (pLast - pFirst > 1)
    {
        --pLast;
        AiPetAction tValue = *pLast;
        *pLast = *pFirst;
        PopHeapHole(pFirst, 0, pLast - pFirst, &tValue, tCompare);
    }
}

// 0x00000001405D1CA0
void sub_00000001405D1CA0(AiPetAction* pFirst, AiPetAction* pLast, CompareActions tCompare)
{
    MakeHeap(pFirst, pLast, tCompare);
    SortHeap(pFirst, pLast, tCompare);
}
