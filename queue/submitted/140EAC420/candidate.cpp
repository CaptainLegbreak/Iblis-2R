// iblis: std:c++17
#include <xmmintrin.h>

void sub_0000000140EAF780(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EAF780
void sub_0000000140EAF7B0(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EAF7B0

struct F4 { __m128 v; __forceinline F4() {} __forceinline F4(__m128 x) : v(x) {} __forceinline F4 operator-(const F4& o) const { return F4(_mm_sub_ps(v, o.v)); } };
template<class C, class F> struct View6 { C* p; unsigned long long s; __forceinline F* At(unsigned int i) const { return (F*)(p + i * (unsigned int)s); } __forceinline F& Lane(unsigned int i, unsigned int j) const { return *(F*)(p + (unsigned int)s * i + j * 4); } };
static __forceinline __m128 SsR(const __m128& a, const __m128& b) { return _mm_sub_ss(a, b); }
static __forceinline float O3(const float& a, const float& b) { return _mm_cvtss_f32(SsR(_mm_set_ss(a), _mm_set_ss(b))); }
static __forceinline void Loop(unsigned int nCount, View6<char, float> td, const char* pB, unsigned int nBStride, const char* pA, unsigned int nAStride)
{
    for (unsigned int i = 0; i < nCount; ++i) { const unsigned long long ob = i * nBStride; const unsigned long long oa = nAStride * i; const unsigned long long od = (unsigned int)td.s * i; int j = 0; { { float& z = *(float*)(td.p + od); z = O3(*(const float*)(pA + (oa + 0ull * 4)), *(const float*)(__builtin_launder(pB) + ob)); } } while (++j < 4) { { float& z = *(float*)(td.p + (od + (unsigned long long)j * 4)); z = O3(*(const float*)(pA + oa + j * 4), *((const float*)(pB + ob) + j)); } } }
}
static __forceinline void Body(char* pDst, unsigned int nDstStride, unsigned int nCount, const char* pA, unsigned int nAStride, const char* pB, unsigned int nBStride)
{
    char* pEnd = pDst + nDstStride * nCount;
    const bool bPackedA = nAStride == 16;
    const bool bPackedB = nBStride == 16;
    if (nDstStride == 16 && (bPackedA | bPackedB))
    {
        if (bPackedA & bPackedB)
        {
            char* pLast = pEnd - 16;
 while (pDst <= pLast) { const __m128 a = *(const __m128*)pA; const __m128 b = *(const __m128*)pB; const F4 v = F4(_mm_sub_ps(a, b)); pDst += 16; pB += 16; pA += 16; *(__m128*)(pDst - 16) = v.v; }
        }
        else if (nAStride != 16)
            sub_0000000140EAF780(pB, pA, pDst, pEnd);
        else
            sub_0000000140EAF7B0(pA, pB, pDst, pEnd);
        return;
    }
    View6<char, float> td = { pDst, nDstStride }; Loop(nCount, td, pB, nBStride, pA, nAStride);
}

// 0x0000000140EAC420
void sub_0000000140EAC420(char* pDst, unsigned int nDstStride, unsigned int nCount, const char* pA, unsigned int nAStride,
                          const char* pB, unsigned int nBStride, ...)
{
    Body(pDst, nDstStride, nCount, pA, nAStride, pB, nBStride);
}
