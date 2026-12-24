#include <emmintrin.h>

// A four-word vector kept in a float register.
struct Int4_1408088E0
{
    __m128 v;
    Int4_1408088E0() {}
    Int4_1408088E0(__m128 t) : v(t) {}
    static Int4_1408088E0 Load(const unsigned int* p) { return Int4_1408088E0(_mm_loadu_ps((const float*)p)); }
    void Store(unsigned int* p) const { _mm_storeu_ps((float*)p, v); }
    __m128i AsInt() const { return _mm_castps_si128(v); }
    Int4_1408088E0 ByteShiftLeft() const { return Int4_1408088E0(_mm_castsi128_ps(_mm_slli_si128(AsInt(), 1))); }
    Int4_1408088E0 ByteShiftRight() const { return Int4_1408088E0(_mm_castsi128_ps(_mm_srli_si128(AsInt(), 1))); }
    Int4_1408088E0 ShiftLeft(int n) const { return Int4_1408088E0(_mm_castsi128_ps(_mm_slli_epi32(AsInt(), n))); }
    Int4_1408088E0 ShiftRight(int n) const { return Int4_1408088E0(_mm_castsi128_ps(_mm_srli_epi32(AsInt(), n))); }
};
inline Int4_1408088E0 operator^(const Int4_1408088E0& tA, const Int4_1408088E0& tB) { return Int4_1408088E0(_mm_xor_ps(tA.v, tB.v)); }
inline Int4_1408088E0 operator&(const Int4_1408088E0& tA, const Int4_1408088E0& tB) { return Int4_1408088E0(_mm_and_ps(tA.v, tB.v)); }

extern const Int4_1408088E0 g_000000014165B850;   // 0x000000014165B850

// Refills the 156 four-word blocks of an SFMT19937 state.
// 0x00000001408088E0
void sub_00000001408088E0(unsigned int* pState)
{
    unsigned int* p = pState;
    Int4_1408088E0 tC = Int4_1408088E0::Load(pState + 154 * 4);
    Int4_1408088E0 tD = Int4_1408088E0::Load(pState + 155 * 4);
    unsigned int* pEnd = pState + 34 * 4;
    for (; p < pEnd; p += 4)
    {
        const Int4_1408088E0 tA = Int4_1408088E0::Load(p);
        const Int4_1408088E0 tB = Int4_1408088E0::Load(p + 122 * 4);
        const Int4_1408088E0 tNew = (tD.ShiftLeft(18) ^ tC.ByteShiftRight()) ^ ((tB.ShiftRight(11) & g_000000014165B850) ^ (tA.ByteShiftLeft() ^ tA));
        tNew.Store(p);
        tC = tD;
        tD = tNew;
    }
    pEnd += 122 * 4;
    for (; p < pEnd; p += 4)
    {
        const Int4_1408088E0 tA = Int4_1408088E0::Load(p);
        const Int4_1408088E0 tB = Int4_1408088E0::Load(p - 34 * 4);
        const Int4_1408088E0 tNew = (tD.ShiftLeft(18) ^ tC.ByteShiftRight()) ^ ((tB.ShiftRight(11) & g_000000014165B850) ^ (tA.ByteShiftLeft() ^ tA));
        tNew.Store(p);
        tC = tD;
        tD = tNew;
    }
}
