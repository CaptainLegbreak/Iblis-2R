#include <xmmintrin.h>

void sub_0000000140EAF9D0(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EAF9D0
void sub_0000000140EAFA40(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EAFA40

static __forceinline __m128 LdU(const char* p) { return _mm_loadu_ps((const float*)p); }
static __forceinline __m128 LdR(const char*& p) { const __m128 v = _mm_loadu_ps((const float*)p); p += 16; return v; }
static __forceinline __m128 LdM(const __m128*& p) { return _mm_loadu_ps((const float*)p++); }
static __forceinline void St(char*& p, __m128 v) { _mm_storeu_ps((float*)p, v); p += 16; }
static __forceinline void St2(char*& p, const __m128& v) { p += 16; _mm_storeu_ps((float*)(p - 16), v); }
static __forceinline __m128 Div(__m128 a, __m128 b) { return _mm_div_ps(a, b); }
static __forceinline __m128 DivR(const __m128& a, const __m128& b) { return _mm_div_ps(a, b); }
struct F4 { __m128 v; __forceinline F4() {} __forceinline F4(__m128 x) : v(x) {} __forceinline F4 operator/(const F4& o) const { return F4(_mm_div_ps(v, o.v)); } };
struct F4L { float f[4]; };
static __forceinline __m128 DivA(const float* a, const float* b) { return _mm_div_ps(_mm_loadu_ps(a), _mm_loadu_ps(b)); }
static __forceinline float OpV(float a, float b) { return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(a), _mm_set_ss(b))); }
static __forceinline float OpR(const float& a, const float& b) { return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(a), _mm_set_ss(b))); }
static __forceinline float OpRV(const float& a, float b) { return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(a), _mm_set_ss(b))); }
static __forceinline float OpVR(float a, const float& b) { return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(a), _mm_set_ss(b))); }
template<class C, class F> struct View1 { C* p; unsigned int s; __forceinline F* At(unsigned int i) const { return (F*)(p + i * s); } __forceinline F& Lane(unsigned int i, unsigned int j) const { return ((F*)(p + i * s))[j]; } };
template<class C, class F> struct View2 { C* p; unsigned int s; __forceinline View2(C* a, unsigned int b) : p(a), s(b) {} __forceinline F* At(const unsigned int& i) const { return (F*)(p + s * i); } __forceinline F& Lane(unsigned int i, unsigned int j) const { return *((F*)(p + s * i) + j); } };
template<class C, class F> struct View3 { C* p; int s; __forceinline F* At(int i) { return (F*)(p + (unsigned int)(s * i)); } __forceinline F& Lane(int i, int j) { return ((F*)(p + (unsigned int)(s * i)))[j]; } };
template<class C, class F> struct View4 { unsigned int s; C* p; __forceinline F* At(unsigned int i) const { return (F*)&p[s * i]; } __forceinline F& Lane(unsigned int i, unsigned int j) const { return At(i)[j]; } };
template<class C, class F> struct View5 { C* p; unsigned long long s; __forceinline F* At(unsigned int i) const { return (F*)(p + (unsigned int)s * i); } __forceinline F& Lane(unsigned int i, unsigned int j) const { return At(i)[j]; } };
template<class C, class F> struct View6 { C* p; unsigned long long s; __forceinline F* At(unsigned int i) const { return (F*)(p + i * (unsigned int)s); } __forceinline F& Lane(unsigned int i, unsigned int j) const { return *(F*)(p + (unsigned int)s * i + j * 4); } };
static __forceinline __m128 SsR(const __m128& a, const __m128& b) { return _mm_div_ss(a, b); }
static __forceinline __m128 SsV(__m128 a, __m128 b) { return _mm_div_ss(a, b); }
static __forceinline __m128 Set(const float& f) { return _mm_set_ss(f); }
static __forceinline float OpS(const float& a, const float& b) { return _mm_cvtss_f32(SsR(_mm_set_ss(a), _mm_set_ss(b))); }
static __forceinline float OpS2(const float& a, const float& b) { const __m128 x = _mm_set_ss(a); const __m128 y = _mm_set_ss(b); return _mm_cvtss_f32(SsR(x, y)); }
static __forceinline float OpS3(const float& a, const float& b) { const __m128 y = _mm_set_ss(b); const __m128 x = _mm_set_ss(a); return _mm_cvtss_f32(SsR(x, y)); }
static __forceinline float OpS4(const float* a, const float* b) { return _mm_cvtss_f32(_mm_div_ss(_mm_load_ss(a), _mm_load_ss(b))); }
static __forceinline void OpT(float* d, const float* a, const float* b) { *d = _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(*a), _mm_set_ss(*b))); }
struct VB { const void* p; int s; __forceinline const float& Lane(const unsigned int& i, unsigned int j) const { return ((const float*)((const char*)p + (unsigned long long)((unsigned int)(s * i))))[j]; } __forceinline const float* At(unsigned int i) const { return (const float*)((const char*)p + (unsigned long long)((unsigned int)(s * i))); } };
struct Off { unsigned long long v; };
static __forceinline unsigned long long Mul(unsigned int i, unsigned int s) { return i * s; }
static __forceinline void MulR(unsigned long long& o, unsigned int i, unsigned int s) { o = i * s; }
static __forceinline const float& At1(const char* p, unsigned long long o, unsigned int j) { return ((const float*)(p + o))[j]; }
static __forceinline const float& At2(const char* p, const unsigned long long& o, unsigned int j) { return ((const float*)(p + o))[j]; }
static __forceinline float Two(const float& a, const float& b) { const __m128 y = _mm_set_ss(b); return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(a), y)) + 0.0f * 0.0f; }
static __forceinline float Sel(const float& a, const float& b) { const __m128 x = _mm_set_ss(a); const __m128 y = _mm_set_ss(b); return b == b ? _mm_cvtss_f32(_mm_div_ss(x, y)) : _mm_cvtss_f32(_mm_div_ss(x, y)); }
static __forceinline float SetPs(const float& a, const float& b) { return _mm_cvtss_f32(_mm_div_ss(_mm_set_ps(0, 0, 0, a), _mm_set_ps(0, 0, 0, b))); }
static __forceinline float Ps1(const float& a, const float& b) { return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(a), _mm_set_ps1(b))); }
static __forceinline float Mv(const float& a, const float& b) { __m128 x = _mm_setzero_ps(); __m128 y = _mm_setzero_ps(); y = _mm_move_ss(y, _mm_load_ss(&b)); x = _mm_move_ss(x, _mm_load_ss(&a)); return _mm_cvtss_f32(_mm_div_ss(x, y)); }
static __forceinline float Un(const float& a, const float& b) { union { __m128 v; float f[4]; } y; y.v = _mm_set_ss(b); return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(a), y.v)); }
static __forceinline float Cp(const float& a, const float& b) { __m128 y = _mm_set_ss(b); y = _mm_set_ss(b); return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(a), y)); }
static __forceinline void Pf(const void*) {}
template<class T> static __forceinline const T& Same(const T& x) { return x; }
template<class P> static __forceinline const float& Ld(const P* p, const unsigned long long& o, unsigned int j) { return *(const float*)((const char*)p + o + j * 4); }
static __forceinline __m128 DvV(__m128 a, __m128 b) { return _mm_div_ss(a, b); }
static __forceinline __m128 DvR(const __m128& a, const __m128& b) { return _mm_div_ss(a, b); }
struct F1 { __m128 v; __forceinline F1() {} __forceinline F1(__m128 x) : v(x) {} __forceinline F1(const float& f) : v(_mm_set_ss(f)) {} __forceinline explicit F1(const float* f) : v(_mm_load_ss(f)) {} __forceinline F1 operator/(const F1& o) const { return F1(_mm_div_ss(v, o.v)); } };
static __forceinline F1 DvF(F1 a, F1 b) { return a / b; }
static __forceinline F1 DvFr(const F1& a, const F1& b) { return a / b; }
static __forceinline float Fl(float a, float b) { return a / b; }
static __forceinline float FlR(const float& a, const float& b) { return a / b; }
struct SO { template<class T> static __forceinline T Op(const T& a, const T& b) { return a / b; } };
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline void Loop(const char* pA, unsigned int nAStride, const char* pB, unsigned int nBStride, View5<char, float> td, unsigned int nCount)
{
    for (unsigned int i = 0; i < nCount; ++i) { const float y = *(const volatile float*)(pB + i * nBStride); const float x = *(const volatile float*)(pA + i * nAStride); *td.At(i) = x / y; }
}
static __forceinline void Body(char* pDst, unsigned int nAStride, unsigned int nDstStride, const char* pB, unsigned int nCount, unsigned int nBStride, const char* pA)
{
    char* pEnd = pDst + nDstStride * nCount;
    const bool bPackedB = nBStride == 4;
    const bool bPackedA = nAStride == 4;
    if (nDstStride == 4 && (bPackedB | bPackedA))
    {
        if (bPackedB & bPackedA)
        {
            char* pLast = pEnd - 16;
            for (; pDst <= pLast; ) { const F4 a(*(const __m128*)pA); const F4 b(*(const __m128*)pB); pDst += 16; pA += 16; pB += 16; const F4 v = a / b; _mm_storeu_ps((float*)pDst - 4, v.v); }
            const F4 a(*(const __m128*)pA); const F4 b(*(const __m128*)pB); const int n = (int)((float*)pEnd - (float*)pDst); const F4 f = a / b; const __m128 v = f.v; switch (n)
            {
            case 3: _mm_store_ss((float*)pDst + 2, _mm_shuffle_ps(v, v, 0xAA));
            case 2: _mm_store_ss((float*)pDst + 1, _mm_shuffle_ps(v, v, 0x55));
            case 1: _mm_store_ss((float*)pDst, v);
            }
        }
        else if (nAStride != 4)
            sub_0000000140EAF9D0(pB, pA, pDst, pEnd);
        else
            sub_0000000140EAFA40(pA, pB, pDst, pEnd);
        return;
    }
    View5<char, float> td = { pDst, nDstStride }; Loop(pA, nAStride, pB, nBStride, td, nCount);
}

// 0x0000000140EACA50
void sub_0000000140EACA50(char* pDst, unsigned int nDstStride, unsigned int nCount, const char* pA, unsigned int nAStride,
                          const char* pB, unsigned int nBStride, ...)
{
    Body(pDst, nAStride, nDstStride, pB, nCount, nBStride, pA);
}
