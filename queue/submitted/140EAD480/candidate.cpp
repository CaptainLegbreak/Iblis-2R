// iblis: std:c++17
#include <xmmintrin.h>
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

void sub_0000000140EB01E0(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EB01E0
void sub_0000000140EB0250(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EB0250

struct F4 { __m128 v; __forceinline F4() {} __forceinline F4(__m128 x) : v(x) {} __forceinline F4 operator<(const F4& o) const { return F4(_mm_cmple_ps(v, o.v)); } };
static __forceinline float OpRV(const float& a, float b) { return _mm_cvtss_f32(_mm_cmpgt_ss(_mm_set_ss(a), _mm_set_ss(b))); }
static __forceinline float OpVV(float a, float b) { return _mm_cvtss_f32(_mm_cmpgt_ss(_mm_set_ss(a), _mm_set_ss(b))); }
template<class C, class F> struct View6 { C* p; unsigned long long s; __forceinline F* At(unsigned int i) const { return (F*)(p + i * (unsigned int)s); } __forceinline F& Lane(unsigned int i, unsigned int j) const { return *(F*)(p + (unsigned int)s * i + j * 4); } };
static __forceinline __m128 SsR(const __m128& a, const __m128& b) { return _mm_cmple_ss(a, b); }
static __forceinline float OpS2(const float& a, const float& b) { const __m128 x = _mm_set_ss(a); const __m128 y = _mm_set_ss(b); return _mm_cvtss_f32(SsR(x, y)); }
static __forceinline float OpLT2(const float& a, const float& b) { const float y = b; const float x = a; return _mm_cvtss_f32(_mm_cmplt_ss(_mm_set_ss(y), _mm_set_ss(x))); }
static __forceinline void Loop(View6<char, float> td, const char* pB, unsigned int nBStride, unsigned long long nCount, const char* pA, unsigned int nAStride)
{
    for (unsigned int i = 0; i < nCount; ++i) { const __m128 y = _mm_set_ss(*(const volatile float*)(pB + i * nBStride)); const __m128 x = _mm_set_ss(*(const volatile float*)(pA + i * nAStride)); *(float*)(td.p + (unsigned int)td.s * i) = _mm_cvtss_f32(SsR(x, y)); } 
}
static __forceinline unsigned int Mul(const unsigned int& a, const unsigned int& b) { return a * b; }
static __forceinline void Body(char* pDst, unsigned int nDstStride, long long nCount, const char* pB, unsigned int nBStride, const char* pA, unsigned int nAStride)
{
    struct W_pEnd_0 { char* v; }; W_pEnd_0 w_pEnd; w_pEnd.v = pDst + (unsigned int)nDstStride * (unsigned int)nCount; char*& pEnd = w_pEnd.v;
    const bool bPackedA = nAStride == 4;
    const bool bPackedB = nBStride == 4;
    if (nDstStride == 4 && (bPackedA | bPackedB))
    {
        if (bPackedA & bPackedB)
        {
            char* pLast = pEnd - 16;
            for (; pDst <= pLast; ) { const F4 a(*(const __m128*)pA); const F4 b(*(const __m128*)pB); pDst += 16; pA += 16; pB += 16; const F4 v = a < b; _mm_storeu_ps((float*)pDst - 4, v.v); }
            const F4 a(*(const __m128*)pA); const F4 b(*(const __m128*)pB); const int n = (int)((float*)pEnd - (float*)pDst); const F4 f = a < b; const __m128 v = f.v; switch (n)
            {
            case 3: _mm_store_ss((float*)pDst + 2, _mm_shuffle_ps(v, v, 0xAA));
            case 2: _mm_store_ss((float*)pDst + 1, _mm_shuffle_ps(v, v, 0x55));
            case 1: _mm_store_ss((float*)pDst, v);
            }
        }
        else if (nAStride != 4)
            sub_0000000140EB01E0(pB, pA, pDst, pEnd);
        else
            sub_0000000140EB0250(pA, pB, pDst, pEnd);
        return;
    }
    View6<char, float> td = { pDst, nDstStride }; Loop(td, pB, nBStride, nCount, pA, nAStride);
}

// 0x0000000140EAD480
void sub_0000000140EAD480(char* pDst, unsigned int nDstStride, unsigned int nCount, const char* pA, int nAStride,
                          const char* pB, unsigned int nBStride, ...)
{
    Body(pDst, nDstStride, nCount, pB, nBStride, pA, nAStride);
}
