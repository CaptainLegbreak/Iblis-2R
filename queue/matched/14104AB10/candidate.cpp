// 0x000000014104AB10: makes a pair of values from the two given doubles.

void* sub_00000001402DCFB0(void* pValue); // 0x00000001402DCFB0

struct Pair_14104AB10
{
    double aValues[2];
};

// 0x000000014104AB10
Pair_14104AB10* sub_000000014104AB10(Pair_14104AB10* pOut, const double* pFirst, const double* pSecond)
{
    Pair_14104AB10 tPair;
    struct { unsigned long long v; } nCountHeld;   // non-original: a one-member struct decides the register
    nCountHeld.v = 2; unsigned long long& nCount = nCountHeld.v;
    double* c_pValue = tPair.aValues; double* pValue = c_pValue;
    do
    {
        sub_00000001402DCFB0(pValue);
        ++pValue;
    } while (--nCount);
    tPair.aValues[0] = *pFirst;
    tPair.aValues[1] = *pSecond;
    *pOut = tPair;
    return pOut;
}
