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

struct Random_1407A5CD0
{
    unsigned int* pState;                   // 0x00
    unsigned int nIndex;                    // 0x08
};
struct Numbers_1407A5CD0
{
    unsigned int* p;                        // 0x00
    unsigned int nCount;                    // 0x08
};
// Fills a run of numbers with random ones.
// 0x00000001407A5CD0
void sub_00000001407A5CD0(Random_1407A5CD0* pRandom, const Numbers_1407A5CD0& tOut)
{
    unsigned int nLeft = tOut.nCount;
    // __restrict (allowed with a proof by the owner, 2026-12-30). pOut and p never overlap: p walks the generator's own
    // state, 0x9C0 bytes that the constructor 0x140797890 allocates, and the numbers go to the caller's array. Only the
    // generator knows the state's address: its class (vtable 0x141669DA0) keeps it in the object, the refill 0x1407977C0
    // is called from that class's functions alone, and none of them, nor the constructors, returns or stores it elsewhere.
    // The original compiler had the promise too: the image calls memcpy for the last loop, with the loop's trip count
    // (((bytes - 1) >> 2) + 1) as the length, which this compiler does only when it knows that the two don't overlap.
    unsigned int* __restrict pOut = tOut.p;
    unsigned int nIndex = pRandom->nIndex;
    while (nLeft)
    {
        nIndex = (nIndex + 3) & ~3;
        int nHave = 0x270 - nIndex;
        if (nHave <= 0)
        {
            sub_00000001407977C0(pRandom->pState);
            nIndex = 0;
            nHave = 0x270;
        }
        unsigned int nTake = nHave;
        if (nLeft < nTake)
            nTake = nLeft;
        const unsigned int* p = pRandom->pState + nIndex;
        const unsigned int* const pEnd = p + nTake;
        nLeft -= nTake;
        nIndex += nTake;
        for (; p <= pEnd - 4; p += 4)
        {
            _mm_storeu_ps((float*)pOut, _mm_load_ps((const float*)p));
            pOut += 4;
        }
        for (; p < pEnd; ++p)
            *pOut++ = *p;
    }
    pRandom->nIndex = nIndex;
}
