// LibTomMath s_mp_sub: unsigned c = |a| - |b| with |a| >= |b|, 28-bit digits; grows c, subtracts with borrow,
// zeroes the digits c no longer uses and clamps it.
struct IntArray_141444510;
int sub_0000000141444510(IntArray_141444510* pArray, int nNeeded);   // 0x0000000141444510

struct MpInt_141446670
{
    int nUsed;                              // 0x00
    int nAlloc;                             // 0x04
    int nSign;                              // 0x08
    int n0C;                                // 0x0C
    unsigned int* pDigits;                  // 0x10
};

struct mp_int;

// 0x0000000141446670
int sub_0000000141446670(const mp_int * aArg, const mp_int * bArg, mp_int * cArg)
{
    MpInt_141446670* a = (MpInt_141446670*)aArg;
    MpInt_141446670* b = (MpInt_141446670*)bArg;
    MpInt_141446670* c = (MpInt_141446670*)cArg;
    int nMin = b->nUsed;
    int nMax = a->nUsed;
    if (c->nAlloc < nMax)
    {
        int nResult = sub_0000000141444510(reinterpret_cast<IntArray_141444510*>(c), nMax);
        if (nResult != 0)
            return nResult;
    }
    int nOldUsed = c->nUsed;
    c->nUsed = nMax;
    {
        unsigned int* pA = a->pDigits;
        unsigned int* pB = b->pDigits;
        unsigned int* pC = c->pDigits;
        unsigned int u = 0;
        int i;
        for (i = 0; i < nMin; i++)
        {
            *pC = (*pA++ - *pB++) - u;
            u = *pC >> 31;
            *pC++ &= 0x0FFFFFFF;
        }
        for (; i < nMax; i++)
        {
            *pC = *pA++ - u;
            u = *pC >> 31;
            *pC++ &= 0x0FFFFFFF;
        }
        for (i = c->nUsed; i < nOldUsed; i++)
            *pC++ = 0;
    }
    while (c->nUsed > 0 && c->pDigits[c->nUsed - 1] == 0)
        --c->nUsed;
    if (c->nUsed == 0)
        c->nSign = 0;
    return 0;
}
