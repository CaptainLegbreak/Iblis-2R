// Signs of a stream of 4-int vectors: -1 or 1.
// Packed 16-byte output strides go to the contiguous version.
#include <emmintrin.h>
void sub_0000000140ED5DD0(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED5DD0

inline int Op_140ED19B0(const int* pValue)
{
    return (*pValue >> 31) | 1;
}

// 0x0000000140ED19B0
void sub_0000000140ED19B0(int* pOut, unsigned int nOutStride, const int* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 16)
    {
        sub_0000000140ED5DD0((float*)pOut, (const float*)pIn, nCount * 4);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    do
    {
        pOut[0] = Op_140ED19B0(&pIn[0]);
        pOut[1] = Op_140ED19B0(&pIn[1]);
        pOut[2] = Op_140ED19B0(&pIn[2]);
        pOut[3] = Op_140ED19B0(&pIn[3]);
        pIn = (const int*)((const char*)pIn + nInStride);
        pOut = (int*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
