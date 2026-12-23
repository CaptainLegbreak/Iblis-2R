// Signs of a stream of ints: -1 or 1.
// Packed 4-byte output strides go to the contiguous version.
#include <emmintrin.h>
void sub_0000000140ED5DD0(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED5DD0

inline int Op_140ED1680(const int* pValue)
{
    return (*pValue >> 31) | 1;
}

// 0x0000000140ED1680
void sub_0000000140ED1680(int* pOut, unsigned int nOutStride, const int* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 4)
    {
        sub_0000000140ED5DD0((float*)pOut, (const float*)pIn, nCount);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    do
    {
        pOut[0] = Op_140ED1680(&pIn[0]);
        pIn = (const int*)((const char*)pIn + nInStride);
        pOut = (int*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
