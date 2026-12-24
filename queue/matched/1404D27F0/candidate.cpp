// Sifts a hole down a heap of 16-byte (object, value) pairs ordered by the int at +0x1F8 of the object, then pushes
// the held pair back up (the STL's pop-heap hole step).
struct Object_1404D27F0
{
    char unk0x000[0x1F8];
    int nKey;                               // 0x1F8
};

struct Pair_1404D27F0
{
    Object_1404D27F0* pObject;              // 0x00
    unsigned long long nValue;              // 0x08

    Pair_1404D27F0(const Pair_1404D27F0&) = default;
    Pair_1404D27F0& operator=(const Pair_1404D27F0& tOther)
    {
        pObject = tOther.pObject;
        nValue = tOther.nValue;
        return *this;
    }
};

struct Less_1404D27F0
{
    bool operator()(Pair_1404D27F0 tLeft, Pair_1404D27F0 tRight) const
    {
        return tLeft.pObject->nKey < tRight.pObject->nKey;
    }
};

// 0x00000001404D27F0
void sub_00000001404D27F0(Pair_1404D27F0* pFirst, long long nHole, long long nBottom, Pair_1404D27F0&& tValue, Less_1404D27F0 tLess)
{
    const long long nTop = nHole;
    long long nChild = 2 * nHole + 2;
    while (nChild < nBottom)
    {
        if (tLess(pFirst[nChild], pFirst[nChild - 1]))
            --nChild;
        pFirst[nHole] = pFirst[nChild];
        nHole = nChild;
        nChild = 2 * nChild + 2;
    }
    if (nChild == nBottom)
    {
        pFirst[nHole] = pFirst[nChild - 1];
        nHole = nChild - 1;
    }
    while (nHole > nTop)
    {
        const long long nParent = (nHole - 1) >> 1;
        if (!tLess(pFirst[nParent], tValue))
            break;
        pFirst[nHole] = pFirst[nParent];
        nHole = nParent;
    }
    pFirst[nHole] = tValue;
}
