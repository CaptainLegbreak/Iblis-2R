// iblis: std:c++17

// A comparison: a function taking the two items and two extra values.
struct Compare_140112270
{
    struct Extra
    {
        int nFirst;                         // 0x00
        int nSecond;                        // 0x04
        void* p08;                          // 0x08
    };

    int (*pfnLess)(void* pLeft, void* pRight, int nSecond, int nFirst);   // 0x00
    Extra tExtra;                           // 0x08

    Compare_140112270(const Compare_140112270& o) : pfnLess(o.pfnLess), tExtra(o.tExtra) {}

    bool operator()(void* pLeft, void* pRight) const { return pfnLess(pLeft, pRight, tExtra.nSecond, tExtra.nFirst) != 0; }
};

inline void PushHeapByIndex_140112270(void** pFirst, long long nHole, long long nTop, void*& rValue, Compare_140112270 tPred)
{
    while (nHole > nTop)
    {
        long long nIdx = (nHole - 1) >> 1;
        if (!tPred(pFirst[nIdx], rValue))
            break;
        pFirst[nHole] = pFirst[nIdx];
        nHole = nIdx;
    }
    pFirst[nHole] = rValue;
}

// Heap sift-down from a hole followed by a sift-up of the value (the standard library's pop-heap helper, by index).
// 0x0000000140112270
void sub_0000000140112270(void** pFirst, long long nHole, long long nBottom, void*& rValue, Compare_140112270& tPred)
{
    const long long nTop = nHole;
    long long nIdx = 2 * nHole + 2;
    for (; nIdx < nBottom; nIdx = 2 * nIdx + 2)
    {
        if (tPred(pFirst[nIdx], pFirst[nIdx - 1]))
            --nIdx;
        pFirst[nHole] = pFirst[nIdx];
        nHole = nIdx;
    }
    if (nIdx == nBottom)
    {
        pFirst[nHole] = pFirst[nIdx - 1];
        nHole = nIdx - 1;
    }
    PushHeapByIndex_140112270(pFirst, nHole, nTop, rValue, tPred);
}
