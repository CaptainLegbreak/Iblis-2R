// iblis: std:c++17
#include <xmmintrin.h>

void sub_0000000140EB0330(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EB0330
void sub_0000000140EB02C0(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EB02C0

struct F4 { __m128 v; __forceinline F4() {} __forceinline F4(__m128 x) : v(x) {} __forceinline F4 operator<(const F4& o) const { return F4(_mm_cmple_ps(v, o.v)); } };
static __forceinline float OpRV(const float& a, float b) { return _mm_cvtss_f32(_mm_cmpge_ss(_mm_set_ss(a), _mm_set_ss(b))); }
template<class C, class F> struct View6 { C* p; unsigned long long s; __forceinline F* At(unsigned int i) const { return (F*)(p + i * (unsigned int)s); } __forceinline F& Lane(unsigned int i, unsigned int j) const { return *(F*)(p + (unsigned int)s * i + j * 4); } };
static __forceinline __m128 SsR(const __m128& a, const __m128& b) { return _mm_cmpge_ss(a, b); }
static __forceinline float OpS2(const float& a, const float& b) { const __m128 x = _mm_set_ss(a); const __m128 y = _mm_set_ss(b); return _mm_cvtss_f32(SsR(x, y)); }
static __forceinline void Loop(View6<char, float> td, const char* pB, unsigned int nBStride, unsigned int nCount, const char* pA, unsigned int nAStride)
{
    for (unsigned int i = 0; i < nCount; ++i) { const unsigned long long ob = nBStride * i; const unsigned int od = (unsigned int)td.s * i; const unsigned long long oa = nAStride * i; unsigned int j = 0; { { float& z = *(float*)(td.p + od + 0 * 4); z = OpRV(*(const float*)(pA + (oa + (unsigned long long)0 * 4)), *(const float*)(__builtin_launder(pB) + ob)); } } do { ++j; ((float*)(td.p + od))[j] = OpS2(*(const float*)(pA + (oa + (unsigned long long)j * 4)), *(const float*)(pB + ob + j * 4)); } while (j != 1); }
}
static __forceinline void Body(char* pDst, unsigned int nDstStride, unsigned int nCount, const char* pB, unsigned int nBStride, const char* pA, unsigned int nAStride)
{
    char* pEnd = pDst + nDstStride * nCount;
    const bool bPackedA = nAStride == 8;
    const bool bPackedB = nBStride == 8;
    if (nDstStride == 8 && (bPackedA | bPackedB))
    {
        if (bPackedA & bPackedB)
        {
            char* pLast = pEnd - 16;
            for (; pDst <= pLast; ) { const F4 a(*(const __m128*)pA); const F4 b(*(const __m128*)pB); pDst += 16; pA += 16; pB += 16; const F4 v = b < a; _mm_storeu_ps((float*)pDst - 4, v.v); }
            const F4 a(*(const __m128*)pA); const F4 b(*(const __m128*)pB); const int n = (int)((float*)pEnd - (float*)pDst); const F4 f = b < a; const __m128 v = f.v; switch (n)
            {
            case 3: _mm_store_ss((float*)pDst + 2, _mm_shuffle_ps(v, v, 0xAA));
            case 2: _mm_store_ss((float*)pDst + 1, _mm_shuffle_ps(v, v, 0x55));
            case 1: _mm_store_ss((float*)pDst, v);
            }
        }
        else if (nAStride != 8)
            sub_0000000140EB0330(pB, pA, pDst, pEnd);
        else
            sub_0000000140EB02C0(pA, pB, pDst, pEnd);
        return;
    }
    View6<char, float> td = { pDst, nDstStride }; Loop(td, pB, nBStride, nCount, pA, nAStride);
}

// 0x0000000140EAE030
void sub_0000000140EAE030(char* pDst, unsigned int nDstStride, unsigned int nCount, const char* pA, unsigned int nAStride,
                          const char* pB, unsigned int nBStride, ...)
{
    Body(pDst, nDstStride, nCount, pB, nBStride, pA, nAStride);
}
