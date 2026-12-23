// Signs of a stream of 2-int vectors: -1 or 1.
// Packed 8-byte output strides go to the contiguous version.
#include <emmintrin.h>
void sub_0000000140ED5DD0(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED5DD0

inline int Op_140ED1750(const int* pValue)
{
    return (*pValue >> 31) | 1;
}

// 0x0000000140ED1750
void sub_0000000140ED1750(int* pOut, unsigned int nOutStride, const int* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 8)
    {
        sub_0000000140ED5DD0((float*)pOut, (const float*)pIn, nCount * 2);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    do
    {
        pOut[0] = Op_140ED1750(&pIn[0]);
        pOut[1] = Op_140ED1750(&pIn[1]);
        pIn = (const int*)((const char*)pIn + nInStride);
        pOut = (int*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
