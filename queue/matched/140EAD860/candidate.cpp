// iblis: std:c++17
#include <xmmintrin.h>

void sub_0000000140EB05A0(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EB05A0
void sub_0000000140EB05D0(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EB05D0

struct F4 { __m128 v; __forceinline F4() {} __forceinline F4(__m128 x) : v(x) {} __forceinline F4 operator<(const F4& o) const { return F4(_mm_cmple_ps(v, o.v)); } };
template<class C, class F> struct View6 { C* p; unsigned long long s; __forceinline F* At(unsigned int i) const { return (F*)(p + i * (unsigned int)s); } __forceinline F& Lane(unsigned int i, unsigned int j) const { return *(F*)(p + (unsigned int)s * i + j * 4); } };
static __forceinline float O1(const float& a, const float& b) { return _mm_cvtss_f32(_mm_cmple_ss(_mm_set_ss(a), _mm_set_ss(b))); }
static __forceinline float O2(float a, float b) { return _mm_cvtss_f32(_mm_cmple_ss(_mm_set_ss(a), _mm_set_ss(b))); }
static __forceinline void Loop(unsigned int nCount, const char* pB, unsigned int nBStride, const char* pA, unsigned int nAStride, View6<char, float> td)
{
    for (unsigned int i = 0; i < nCount; ++i) { const unsigned long long ob = nBStride * i; const unsigned long long oa = i * nAStride; const unsigned long long od = (unsigned int)td.s * i; unsigned int j = 0; { { float& z = ((float*)(td.p + od))[j]; z = O1(*(const float*)(pA + (j * 4 + oa)), *(const float*)(__builtin_launder(pB) + j * 4 + ob)); } } j = 1; do { const float v = O2(*(const float*)(pA + (oa + (unsigned long long)j * 4)), *(const float*)(pB + (ob + (unsigned long long)j * 4))); *(float*)(td.p + (od + j * 4)) = v; } while (++j < 4); }
}
static __forceinline void Body(unsigned int nCount, char* pDst, unsigned int nDstStride, const char* pA, unsigned int nAStride, const char* pB, unsigned int nBStride)
{
    char* pEnd = pDst + nDstStride * nCount;
    const bool bPackedA = nAStride == 16;
    const bool bPackedB = nBStride == 16;
    if (nDstStride == 16 && (bPackedA | bPackedB))
    {
        if (bPackedA & bPackedB)
        {
            char* pLast = pEnd - 16;
            while (pDst <= pLast) { const F4 b(*(const __m128*)pB); const F4 a(*(const __m128*)pA); const F4 v = F4(_mm_cmple_ps(a.v, b.v)); pB += 16; pDst += 16; pA += 16; *(__m128*)(pDst - 16) = v.v; }
        }
        else if (nAStride != 16)
            sub_0000000140EB05A0(pB, pA, pDst, pEnd);
        else
            sub_0000000140EB05D0(pA, pB, pDst, pEnd);
        return;
    }
    View6<char, float> td = { pDst, nDstStride }; Loop(nCount, pB, nBStride, pA, nAStride, td);
}

// 0x0000000140EAD860
void sub_0000000140EAD860(char* pDst, unsigned int nDstStride, unsigned int nCount, const char* pA, unsigned int nAStride,
                          const char* pB, unsigned int nBStride, ...)
{
    Body(nCount, pDst, nDstStride, pA, nAStride, pB, nBStride);
}
