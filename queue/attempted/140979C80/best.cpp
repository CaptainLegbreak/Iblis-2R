// 0x0000000140979C80  copies a range of {int, vector} pairs into uninitialized storage, returns the end of the destination

struct Vector_140979C80
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10
};

struct Pair_140979C80
{
    int nKey;                                        // +0x00
    Vector_140979C80 tValue;                              // +0x08
};

void sub_000000014057EA60(Vector_140979C80* pDest, const Vector_140979C80* pSource);   // 0x000000014057EA60

static inline void Construct(Pair_140979C80* pDest, const Pair_140979C80& tSource)
{
    pDest->nKey = tSource.nKey;
    pDest->tValue.pFirst = nullptr;
    pDest->tValue.pLast = nullptr;
    pDest->tValue.pEnd = nullptr;
    sub_000000014057EA60(&pDest->tValue, &tSource.tValue);
}

// 0x0000000140979C80
Pair_140979C80* sub_0000000140979C80(const Pair_140979C80* pFirst, const Pair_140979C80* pLast, Pair_140979C80* pDest)
{
    while (pFirst != pLast)
    {
        Construct(pDest, *pFirst);
        ++pDest;
        ++pFirst;
    }
    return pDest;
}
