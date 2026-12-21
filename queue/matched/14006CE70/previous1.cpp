#include <stdlib.h>

namespace
{
    // 0x0000000140078280
    __declspec(noinline) void sub_0000000140078280_impl(unsigned int* pValue)
    {
        *pValue = (*pValue - 0x1964DEBA) ^ 0x5E0ABFE3;
    }
}

inline void sub_0000000140078280(unsigned int* pValue)
{
    sub_0000000140078280_impl(pValue);
}

// Fills *pOut with a fixed seed run through the scrambler, then returns pOut.
// 0x000000014006CE70
unsigned int* sub_000000014006CE70(unsigned int* pOut)
{
    unsigned int nValue = 0x3C03AF92u;
    sub_0000000140078280(&nValue);
    *pOut = _rotr(nValue + 0xC66200ABu, 5) ^ 0x540DFF74u;
    return pOut;
}
