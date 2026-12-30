#include <emmintrin.h>

// A four-word vector kept in a float register.
struct Int4_1407977C0
{
    __m128 v;
    Int4_1407977C0() {}
    Int4_1407977C0(const Int4_1407977C0& t) : v(t.v) {}
    Int4_1407977C0(__m128 t) : v(t) {}
    static Int4_1407977C0 Load(const unsigned int* p) { return Int4_1407977C0(_mm_load_ps((const float*)p)); }
    void Store(unsigned int* p) const { _mm_store_ps((float*)p, v); }
    __m128i AsInt() const { return _mm_castps_si128(v); }
    Int4_1407977C0 ByteShiftLeft() const { return Int4_1407977C0(_mm_castsi128_ps(_mm_slli_si128(AsInt(), 1))); }
    Int4_1407977C0 ByteShiftRight() const { return Int4_1407977C0(_mm_castsi128_ps(_mm_srli_si128(AsInt(), 1))); }
    Int4_1407977C0 ShiftLeft(int n) const { return Int4_1407977C0(_mm_castsi128_ps(_mm_slli_epi32(AsInt(), n))); }
    Int4_1407977C0 ShiftRight(int n) const { return Int4_1407977C0(_mm_castsi128_ps(_mm_srli_epi32(AsInt(), n))); }
};
inline Int4_1407977C0 operator^(const Int4_1407977C0& tA, const Int4_1407977C0& tB) { return Int4_1407977C0(_mm_xor_ps(tA.v, tB.v)); }
inline Int4_1407977C0 operator&(const Int4_1407977C0& tA, const Int4_1407977C0& tB) { return Int4_1407977C0(_mm_and_ps(tA.v, tB.v)); }

extern const Int4_1407977C0 g_0000000141579AB0;   // 0x0000000141579AB0

// One step of the generator: the next four words from two blocks of the state and the last two results.
__forceinline Int4_1407977C0 Next(const Int4_1407977C0& tA, const Int4_1407977C0& tB, const Int4_1407977C0& tC, const Int4_1407977C0& tD)
{
    return (tD.ShiftLeft(18) ^ tC.ByteShiftRight()) ^ ((tB.ShiftRight(11) & g_0000000141579AB0) ^ (tA.ByteShiftLeft() ^ tA));
}

// Refills the 156 four-word blocks of an SFMT19937 state.
// 0x00000001407977C0
__declspec(noinline) static void sub_00000001407977C0(unsigned int* pState)
{
    unsigned int* p = pState;
    Int4_1407977C0 tC = Int4_1407977C0::Load(pState + 154 * 4);
    Int4_1407977C0 tD = Int4_1407977C0::Load(pState + 155 * 4);
    unsigned int* pEnd = pState + 34 * 4;
    for (; p < pEnd; p += 4)
    {
        const Int4_1407977C0 tNew = Next(Int4_1407977C0::Load(p), Int4_1407977C0::Load(p + 122 * 4), tC, tD);
        tNew.Store(p);
        tC = tD;
        tD = tNew;
    }
    pEnd += 122 * 4;
    for (; p < pEnd; p += 4)
    {
        const Int4_1407977C0 tNew = Next(Int4_1407977C0::Load(p), Int4_1407977C0::Load(p - 34 * 4), tC, tD);
        tNew.Store(p);
        tC = tD;
        tD = tNew;
    }
}

template <class T> __forceinline const T& Least(const T& a, const T& b) { return b < a ? b : a; }
__forceinline unsigned int LeastV(unsigned int a, unsigned int b) { if (a >= b) a = b; return a; }
__forceinline void Clamp(unsigned int& a, unsigned int b) { if (a >= b) a = b; }
__forceinline void ClampR(unsigned int& a, const unsigned int& b) { if (a >= b) a = b; }
__forceinline unsigned int LeastI(unsigned int a, unsigned int b) { if (a < b) return a; return b; }
struct Random_1407A5F90
{
    unsigned int* pState;                   // 0x00
    unsigned int nIndex;                             // 0x08
};
struct Floats_1407A5F90
{
    float* p;                               // 0x00
    unsigned int nCount;                    // 0x08
};
extern const __m128 g_0000000141579AE0;   // 0x0000000141579AE0
// Turns random bits into floats of a range: the bits make a number from 1 up to 2, which is scaled and moved.
struct Map_1407A5F90
{
    __m128 vMask, vOne, vRange, vMin;
    Map_1407A5F90(float fMin, float fMax)
    {
        vMin = _mm_set_ss(fMin);
        vRange = _mm_sub_ss(_mm_set_ss(fMax), vMin);
        vMin = _mm_sub_ss(vMin, vRange);
        vRange = _mm_shuffle_ps(vRange, vRange, 0);
        vMin = _mm_shuffle_ps(vMin, vMin, 0);
        vMask = g_0000000141579AE0;
        vOne = _mm_set1_ps(1.0f);
    }
    __m128 operator()(__m128 v) const { return _mm_add_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(vMask, v), vOne), vRange), vMin); }
    __m128 operator()(const unsigned int* p) const { return (*this)(_mm_load_ps((const float*)p)); }
};
// Fills a run of floats with random numbers of a range, four at a time.
// 0x00000001407A5F90
void sub_00000001407A5F90(Random_1407A5F90* pRandom, const Floats_1407A5F90& tOut, float fMin, float fMax)
{
    const Map_1407A5F90 tMap(fMin, fMax);
    const Map_1407A5F90& tOp = tMap;
    Random_1407A5F90& rRandom = *pRandom;
    float* pOut = tOut.p;
    unsigned int nLeft = tOut.nCount;
    unsigned int nIndex = rRandom.nIndex;
    while (nLeft)
    {
        nIndex = (nIndex + 3) & ~3;
        int nHave = 0x270 - nIndex;
        if (nHave <= 0)
        {
            sub_00000001407977C0(rRandom.pState);
            nIndex = 0;
            nHave = 0x270;
        }
        unsigned int nTake = nHave;
        if (nLeft < nTake)
            nTake = nLeft;
        const unsigned int* p = rRandom.pState + nIndex;
        const unsigned int* const pEnd = rRandom.pState + ((unsigned long long)nTake + nIndex);
        nLeft -= nTake;
        nIndex += nTake;
        for (; p <= pEnd - 4; p += 4)
        {
            _mm_storeu_ps(pOut, tOp(p));
            pOut += 4;
        }
        if (p < pEnd)
        {
            __m128 v = tOp(_mm_load_ps((const float*)p));
            switch (nTake & 3)
            {
            case 1:
                _mm_store_ss(pOut, v);
                break;
            case 2:
                _mm_storel_pi((__m64*)pOut, v);
                break;
            default:
                _mm_storel_pi((__m64*)pOut, v);
                _mm_store_ss(pOut + 2, _mm_movehl_ps(v, v));
                break;
            }
        }
    }
    rRandom.nIndex = nIndex;
}
