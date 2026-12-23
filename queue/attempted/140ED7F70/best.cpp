// iblis: std:c++17
#include <xmmintrin.h>
// Multiplies two streams of float pairs and adds a third; a stream without a stride is one value for all.

template<class T> __forceinline T Hold1(T v) { T r = v; _ReadWriteBarrier(); T& q = r; return q; }
template<class T> __forceinline T Hold2(const T& v) { T r = v; _ReadWriteBarrier(); const T& q = r; return q; }
template<class T> struct HoldS { T v; };
template<class T> __forceinline T Hold3(T v) { HoldS<T> s; s.v = v; const HoldS<T>& r = s; return r.v; }
template<class T> __forceinline bool Hold4(T v) { bool b = !!v; bool& q = b; return q; }
template<class T> __forceinline int Hold5(T v) { int n = (int)v; int& q = n; return q; }
static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }
static __forceinline const float* Spread(const float* p, float* pBuffer)
{
    const __m128 v = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)p);
    const __m128 vTwice = _mm_movelh_ps(v, v);
    _mm_store_ps(pBuffer, vTwice);
    _mm_store_ps(pBuffer + 4, vTwice);
    return pBuffer;
}
struct Stream_140ED7F70
{
    const float* p;
    unsigned int nStride;
    __forceinline Stream_140ED7F70(const float* p_, unsigned int nStride_, float* pBuffer) : p(p_), nStride(nStride_) { if (nStride == 0) p = Spread(p, pBuffer); }
};
static __forceinline const float* Skip(const float* p, unsigned int nBytes) { return (const float*)((const char*)p + nBytes); }

// 0x0000000140ED7F70
void sub_0000000140ED7F70(float* pOut, unsigned int nOutStride, unsigned int nCount, const float* pA, unsigned int nStrideA, const float* pB, unsigned int nStrideB, const float* pC, unsigned int nStrideC)
{ unsigned int l_nStrideC = nStrideC;
    __declspec(align(32)) float aA[16];
    __declspec(align(32)) float aB[16];
    __declspec(align(32)) float aC[16];
    float* const pEnd = pOut + nCount * 2;
    Stream_140ED7F70 a(pA, nStrideA, aA);
    Stream_140ED7F70 b(pB, nStrideB, aB);
    Stream_140ED7F70 c(pC, l_nStrideC, aC);

    if (a.nStride + b.nStride == 0)
    {
        const __m128 v = _mm_mul_ps(_mm_loadu_ps(a.p), *(const __m128*)b.p);
        while (pOut <= Hold1((pEnd - 8)))
        {
            __m128 v0 = v;
            __m128 v1 = v;
            v0 = _mm_add_ps(v0, *(const __m128*)c.p);
            v1 = _mm_add_ps(v1, *(const __m128*)(4 + c.p));
            c.p = Skip(ArgValue_E(c.p), ArgValue_E(c.nStride * 4));
            _mm_storeu_ps(pOut, v0);
            _mm_storeu_ps(pOut + 4, v1);
            pOut += 8;
        }
    }
    else
    {
        while (pOut <= (pEnd - 8))
        {
            __m128 v0 = _mm_loadu_ps(b.p);
            __m128 v1 = _mm_loadu_ps(4 + b.p);
            b.p = Skip(b.p, 4 * b.nStride);
            v0 = _mm_mul_ps(v0, *(const __m128*)a.p);
            for (long long nNone = 0; nNone < 0; ++nNone) {}
            v1 = _mm_mul_ps(v1, *(const __m128*)(4 + a.p));
            a.p = Skip(a.p, 4 * a.nStride);
            v0 = _mm_add_ps(v0, *(const __m128*)c.p);
            v1 = _mm_add_ps(v1, *(const __m128*)(c.p + 4));
            c.p = Skip(c.p, c.nStride * 4);
            for (int nOnce = 1; nOnce; --nOnce) {}
            _mm_storeu_ps(pOut + 4, v1);
            _mm_storeu_ps(pOut, v0);
            pOut += 8;
        }
    }
    while (pOut < pEnd)
    {
        for (unsigned long long nOnce = 1; nOnce; --nOnce) {}
        float x = a.p[0];
        struct W_y_2 { float v; }; W_y_2 w_y; w_y.v = a.p[1]; float y = w_y.v;
        a.p = Skip(a.p, a.nStride);
        const float by = b.p[1];
        x *= b.p[0];
        { auto t_3527 = b.nStride; b.p = Skip(b.p, t_3527); }
        struct W_cy_3 { float v; }; W_cy_3 w_cy; w_cy.v = c.p[1]; float& cy = w_cy.v;
        y *= by;
        x += c.p[0];
            VanishingLoop(1);
        c.p = Skip(c.p, c.nStride);
            for (int nTwice = 0; nTwice < 2; ++nTwice) {}
        y += cy;
        pOut[0] = x;
        pOut[1] = y;
        pOut += 2;
    }
}
