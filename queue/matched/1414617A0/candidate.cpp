// Full 64 x 64 -> 128-bit unsigned multiply: low half to *pLow, high half to *pHigh.
extern "C" unsigned long long _umul128(unsigned long long a, unsigned long long b, unsigned long long* pHigh);
#pragma intrinsic(_umul128)

// 0x00000001414617A0
void sub_00000001414617A0(unsigned long long a, unsigned long long b, unsigned long long* pLow, unsigned long long* pHigh)
{
    *pLow = _umul128(a, b, pHigh);
}
