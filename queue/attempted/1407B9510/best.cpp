// iblis: std:c++17
// std::_Pop_heap_hole_by_index for 0x258-byte elements (VS2017-era form): moves the hole down to the bottom along the
// larger children, then pushes the value back up from there.
struct Element_1407B9510
{
    char aData[0x258];
    Element_1407B9510& operator=(Element_1407B9510&& tOther);   // 0x00000001407B9060
};

struct Less_1407B9510
{
    bool operator()(const Element_1407B9510& tLeft, const Element_1407B9510& tRight) const;   // 0x00000001407B8C10
};

// 0x00000001407B9510
void sub_00000001407B9510(Element_1407B9510* pFirst, long long nHole, long long nBottom, Element_1407B9510&& tValue, Less_1407B9510 tPred)
{
    const long long nTop = nHole;
    long long nIdx = 2 * nHole + 2;
    for (; nIdx < nBottom; nIdx = 2 * nIdx + 2)
    {
        if (tPred(pFirst[nIdx], pFirst[nIdx - 1]))
            --nIdx;
        pFirst[nHole] = static_cast<Element_1407B9510&&>(pFirst[nIdx]);
        nHole = nIdx;
    }
    if (nIdx == nBottom)
    {
        pFirst[nHole] = static_cast<Element_1407B9510&&>(pFirst[nBottom - 1]);
        nHole = nBottom - 1;
    }
    for (long long nParent = (nHole - 1) >> 1; nTop < nHole && tPred(pFirst[nParent], tValue); nParent = (nHole - 1) >> 1)
    {
        pFirst[nHole] = static_cast<Element_1407B9510&&>(pFirst[nParent]);
        nHole = nParent;
    }
    pFirst[nHole] = static_cast<Element_1407B9510&&>(tValue);
}
