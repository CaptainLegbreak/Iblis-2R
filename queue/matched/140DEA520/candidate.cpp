
// 0x0000000140DEA520
#include <cstring>

void sub_0000000140DEA520(unsigned char* pDest, long long nStride, void* pUnused, const unsigned char* pValues)
{
    for (long long i = 0; i < 16; ++i)
    {
        memset(pDest, pValues[i], 16);
        pDest += nStride;
    }
}
