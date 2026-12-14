// 0x00000001409AC360  copies a range of {int, vector} pairs into uninitialized storage, returns the end of the destination

struct Vector_1409AC360
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10
};

struct Pair_1409AC360
{
    int nKey;                                        // +0x00
    Vector_1409AC360 tValue;                              // +0x08
};

void sub_00000001401EBDB0(Vector_1409AC360* pDest, const Vector_1409AC360* pSource);   // 0x00000001401EBDB0

// 0x00000001409AC360
Pair_1409AC360* sub_00000001409AC360(const Pair_1409AC360* pFirst, const Pair_1409AC360* pLast, Pair_1409AC360* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        pDest->nKey = pFirst->nKey;
        pDest->tValue.pFirst = nullptr;
        pDest->tValue.pLast = nullptr;
        pDest->tValue.pEnd = nullptr;
        sub_00000001401EBDB0(&pDest->tValue, &pFirst->tValue);
    }
    return pDest;
}
