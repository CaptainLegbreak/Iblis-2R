// Absolute values of a stream of 4-int vectors.
// Packed 16-byte output strides go to the contiguous version.
#include <emmintrin.h>
void sub_0000000140ED5CD0(int* pOut, const int* pIn, unsigned int nCount);   // 0x0000000140ED5CD0

struct Int4_140ED18D0
{
    __m128i m;
    __forceinline Int4_140ED18D0() {}
    __forceinline Int4_140ED18D0(__m128i v) : m(v) {}
};
inline void Op_140ED18D0(Int4_140ED18D0* x)
{
    const __m128i s = _mm_srai_epi32(x[0].m, 31);
    x[0].m = _mm_sub_epi32(_mm_xor_si128(x[0].m, s), s);
}

// 0x0000000140ED18D0
void sub_0000000140ED18D0(int* pOut, unsigned int nOutStride, const int* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 16)
    {
        sub_0000000140ED5CD0(pOut, pIn, nCount * 4);
        return;
    }
    char* const pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    do
    {
        {
            Int4_140ED18D0 x[1];
            x[0] = Int4_140ED18D0(_mm_set1_epi32(pIn[0]));
            Op_140ED18D0(&x[0]);
            pOut[0] = _mm_cvtsi128_si32(x[0].m);
        }
        {
            Int4_140ED18D0 x[1];
            x[0] = Int4_140ED18D0(_mm_set1_epi32(pIn[1]));
            Op_140ED18D0(&x[0]);
            pOut[1] = _mm_cvtsi128_si32(x[0].m);
        }
        {
            Int4_140ED18D0 x[1];
            x[0] = Int4_140ED18D0(_mm_set1_epi32(pIn[2]));
            Op_140ED18D0(&x[0]);
            pOut[2] = _mm_cvtsi128_si32(x[0].m);
        }
        {
            Int4_140ED18D0 x[1];
            x[0] = Int4_140ED18D0(_mm_set1_epi32(pIn[3]));
            Op_140ED18D0(&x[0]);
            pOut[3] = _mm_cvtsi128_si32(x[0].m);
        }
        pIn = (const int*)((const char*)pIn + nInStride);
        pOut = (int*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
