// Sifts a hole down a heap of 16-byte (object, value) pairs ordered by the int at +0x1F8 of the object, then pushes
// the held pair back up (the STL's pop-heap hole step).
struct Object_140541090
{
    char unk0x000[0x1F8];
    int nKey;                               // 0x1F8
};

struct Pair_140541090
{
    Object_140541090* pObject;              // 0x00
    unsigned long long nValue;              // 0x08

    Pair_140541090(const Pair_140541090&) = default;
    Pair_140541090& operator=(const Pair_140541090& tOther)
    {
        pObject = tOther.pObject;
        nValue = tOther.nValue;
        return *this;
    }
};

struct Less_140541090
{
    bool operator()(Pair_140541090 tLeft, Pair_140541090 tRight) const
    {
        return tLeft.pObject->nKey < tRight.pObject->nKey;
    }
};

// 0x0000000140541090
void sub_0000000140541090(Pair_140541090* pFirst, long long nHole, long long nBottom, Pair_140541090&& tValue, Less_140541090 tLess)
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
