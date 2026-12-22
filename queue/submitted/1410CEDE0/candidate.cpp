// 0x00000001410CEDE0: makes a pair of values from the two given doubles.

void* sub_00000001403264A0(void* pValue); // 0x00000001403264A0

struct Pair_1410CEDE0
{
    double aValues[2];
};

// 0x00000001410CEDE0
Pair_1410CEDE0* sub_00000001410CEDE0(Pair_1410CEDE0* pOut, const double* pFirst, const double* pSecond)
{
    Pair_1410CEDE0 tPair;
    struct { unsigned long long v; } nCountHeld;   // non-original: a one-member struct decides the register
    nCountHeld.v = 2; unsigned long long& nCount = nCountHeld.v;
    double* c_pValue = tPair.aValues; double* pValue = c_pValue;
    do
    {
        sub_00000001403264A0(pValue);
        ++pValue;
    } while (--nCount);
    tPair.aValues[0] = *pFirst;
    tPair.aValues[1] = *pSecond;
    *pOut = tPair;
    return pOut;
}
