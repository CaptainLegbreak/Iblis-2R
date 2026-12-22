// iblis: std:c++17
#include <xmmintrin.h>

void sub_0000000140EB0BF0(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EB0BF0
void sub_0000000140EB0CF0(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EB0CF0

struct F4 { __m128 v; __forceinline F4() {} __forceinline F4(__m128 x) : v(x) {} __forceinline F4 operator!=(const F4& o) const { return F4(_mm_cmpneq_ps(v, o.v)); } };
template<class C, class F> struct View6 { C* p; unsigned long long s; __forceinline F* At(unsigned int i) const { return (F*)(p + i * (unsigned int)s); } __forceinline F& Lane(unsigned int i, unsigned int j) const { return *(F*)(p + (unsigned int)s * i + j * 4); } };
static __forceinline float O1(const float& a, const float& b) { return _mm_cvtss_f32(_mm_cmpneq_ss(_mm_set_ss(a), _mm_set_ss(b))); }
static __forceinline float O2(float a, float b) { return _mm_cvtss_f32(_mm_cmpneq_ss(_mm_set_ss(a), _mm_set_ss(b))); }
static __forceinline void Loop(const char* pA, unsigned int nAStride, View6<char, float> td, const char* pB, unsigned int nBStride, unsigned int nCount)
{
    for (unsigned int i = 0; i < nCount; ++i) { const unsigned long long ob = i * nBStride; const unsigned long long oa = nAStride * i; const unsigned long long od = (unsigned int)td.s * i; unsigned int j = 0; { *(float*)(td.p + od) = O1(*(const float*)(pA + oa), ((const float*)(__builtin_launder(pB) + ob))[0]); } while (++j < 3) { *(float*)(td.p + (od + j * 4)) = O2(*(const float*)(pA + oa + j * 4), *(const float*)(pB + ob + j * 4)); } }
}
static __forceinline void Body(char* pDst, unsigned int nDstStride, unsigned int nCount, const char* pB, unsigned int nBStride, const char* pA, unsigned int nAStride)
{
    char* pEnd = pDst + nDstStride * nCount;
    const bool bPackedA = nAStride == 12;
    const bool bPackedB = nBStride == 12;
    if (nDstStride == 12 && (bPackedA | bPackedB))
    {
        if (bPackedA & bPackedB)
        {
            char* pLast = pEnd - 16;
            for (; pDst <= pLast; ) { const F4 a(*(const __m128*)pA); const F4 b(*(const __m128*)pB); pDst += 16; pA += 16; pB += 16; const F4 v = a != b; _mm_storeu_ps((float*)pDst - 4, v.v); }
            const F4 a(*(const __m128*)pA); const F4 b(*(const __m128*)pB); const int n = (int)((float*)pEnd - (float*)pDst); const F4 f = a != b; const __m128 v = f.v; switch (n)
            {
            case 3: _mm_store_ss((float*)pDst + 2, _mm_shuffle_ps(v, v, 0xAA));
            case 2: _mm_store_ss((float*)pDst + 1, _mm_shuffle_ps(v, v, 0x55));
            case 1: _mm_store_ss((float*)pDst, v);
            }
        }
        else if (nAStride != 12)
            sub_0000000140EB0BF0(pB, pA, pDst, pEnd);
        else
            sub_0000000140EB0CF0(pA, pB, pDst, pEnd);
        return;
    }
    View6<char, float> td = { pDst, nDstStride }; Loop(pA, nAStride, td, pB, nBStride, nCount);
}

// 0x0000000140EAEBE0
void sub_0000000140EAEBE0(char* pDst, unsigned int nDstStride, unsigned int nCount, const char* pA, unsigned int nAStride,
                          const char* pB, unsigned int nBStride, ...)
{
    Body(pDst, nDstStride, nCount, pB, nBStride, pA, nAStride);
}
