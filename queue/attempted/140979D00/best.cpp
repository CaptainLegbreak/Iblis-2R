// 0x0000000140979D00  copies a range of {int, vector} pairs into uninitialized storage, returns the end of the destination

struct Vector_140979D00
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10
};

struct Pair_140979D00
{
    int nKey;                                        // +0x00
    Vector_140979D00 tValue;                              // +0x08
};

void sub_0000000140267810(Vector_140979D00* pDest, const Vector_140979D00* pSource);   // 0x0000000140267810

// 0x0000000140979D00
Pair_140979D00* sub_0000000140979D00(const Pair_140979D00* pFirst, const Pair_140979D00* pLast, Pair_140979D00* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        pDest->nKey = pFirst->nKey;
        pDest->tValue.pFirst = nullptr;
        pDest->tValue.pLast = nullptr;
        pDest->tValue.pEnd = nullptr;
        sub_0000000140267810(&pDest->tValue, &pFirst->tValue);
    }
    return pDest;
}
