// Signs of a stream of floats: 1 or -1 by the sign bit.
// Packed 4-byte output strides go to the contiguous version.
#include <emmintrin.h>
void sub_0000000140ED4480(unsigned int* pOut, const unsigned int* pIn, unsigned int nCount);   // 0x0000000140ED4480

inline unsigned int Op_140EBF2D0(const unsigned int* pValue)
{
    return (*pValue & 0xBF800000) | 0x3F800000;
}

// 0x0000000140EBF2D0
void sub_0000000140EBF2D0(unsigned int* pOut, unsigned int nOutStride, const unsigned int* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 4)
    {
        sub_0000000140ED4480(pOut, pIn, nCount);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    do
    {
        pOut[0] = Op_140EBF2D0(&pIn[0]);
        pIn = (const unsigned int*)((const char*)pIn + nInStride);
        pOut = (unsigned int*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
