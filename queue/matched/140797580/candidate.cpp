// iblis: std:c++17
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

// Random numbers handed out one by one from the state.
struct Random_1407A5F90
{
    unsigned int* pState;                   // 0x00
    unsigned int nIndex;                    // 0x08
    __forceinline unsigned int Next()
    {
        const unsigned int n = nIndex;
        if (n < 0x270)
        {
            const unsigned int nValue = pState[n];
            nIndex = n + 1;
            return nValue;
        }
        sub_00000001407977C0(pState);
        const unsigned int nValue = pState[0];
        nIndex = 1;
        return nValue;
    }
    // A float from 1 up to 2.
    __forceinline float NextUnit()
    {
        return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(Next() & 0x7FFFFF | 0x3F800000)));
    }
    __forceinline float NextFloat(float fMin, float fMax)
    {
        const float f = NextUnit();
        const float fRange = fMax - fMin;
        return fRange * f + (fMin - fRange);
    }
};
struct Floats_1407A5F90
{
    float* p;                                // 0x00
    unsigned int nCount;                    // 0x08
};
// Numbers that stand a fixed number of bytes apart.
struct Strided_140797580
{
    float* p;                                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    float& operator[](unsigned int i) const { return *(float*)((char*)p + i * nStride); }
};
void sub_00000001407A5F90(Random_1407A5F90* pRandom, const Floats_1407A5F90& tOut, float fMin, float fMax);   // 0x00000001407A5F90
// iblis: differs the verified unit that names it is a jump stub, which only passes its registers on
struct Source_140797580
{
    void* pVtbl;                            // 0x00
    void* aUnknown08[2];                    // 0x08
    Random_1407A5F90 tRandom;                     // 0x18
    void sub_0000000140797580(const Strided_140797580& tOut, const float& fMin, const float& fMax);
};
// Fills numbers that may stand apart; those that lie side by side go to the faster function.
// 0x0000000140797580
void Source_140797580::sub_0000000140797580(const Strided_140797580& tOut, const float& fMin, const float& fMax)
{
    if (tOut.nStride == sizeof(float))
    {
        const Floats_1407A5F90 tRun = { tOut.p, tOut.nCount };
        sub_00000001407A5F90(&tRandom, tRun, fMin, fMax);
        return;
    }
    for (unsigned int i = 0; i < tOut.nCount; ++i)
    {
        tOut[i] = tRandom.NextFloat(fMin, fMax);
    }
}
