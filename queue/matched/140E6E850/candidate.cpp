
// 0x0000000140E6E850
#include <cstring>

void sub_0000000140E6E850(unsigned char* pDest, long long nStride, const unsigned char* pAbove, const unsigned char* pLeft)
{
    for (int r = 0; r < 32; ++r)
    {
        memset(pDest, pLeft[r], 32);
        pDest += nStride;
    }
}
