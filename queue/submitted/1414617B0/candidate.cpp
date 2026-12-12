extern "C" unsigned long long _umul128(unsigned long long a, unsigned long long b, unsigned long long* pHigh);
#pragma intrinsic(_umul128)

// 0x00000001414617B0
unsigned long long sub_00000001414617B0(unsigned long long a, unsigned long long b, unsigned long long* pCarry)
{
    unsigned long long nHigh = 0;
    unsigned long long nLow = _umul128(a, b, &nHigh);
    nLow += *pCarry;
    nHigh += nLow < *pCarry;
    *pCarry = nHigh;
    return nLow;
}
