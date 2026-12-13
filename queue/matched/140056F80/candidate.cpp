// Dynamic initializer of a global made of two pairs of SIMD lanes (stands for the compiler's ??__E function).

typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int m128i_i32[4]; } __m128i;

extern "C" __m128 _mm_setzero_ps();
extern "C" __m128i _mm_set1_epi32(int n);
extern "C" __m128 _mm_castsi128_ps(__m128i v);

struct SimdPair
{
    __m128 vLow;        // 0x00
    __m128 vHigh;       // 0x10
};

struct SimdPairConstants
{
    SimdPair tFirst;    // 0x00
    SimdPair tSecond;   // 0x20
};

// Inferred names: the by-value makers are inlined; their nesting gives the original's register order.
inline SimdPair MakeSimdPair(__m128 vLow, __m128 vHigh)
{
    SimdPair tPair;
    tPair.vLow = vLow;
    tPair.vHigh = vHigh;
    return tPair;
}

inline SimdPairConstants MakeSimdPairConstants(SimdPair tFirst, SimdPair tSecond)
{
    SimdPairConstants tConstants;
    tConstants.tFirst = tFirst;
    tConstants.tSecond = tSecond;
    return tConstants;
}
extern SimdPairConstants g_0000000141EBB710;   // 0x0000000141EBB710

// 0x0000000140056F80
void sub_0000000140056F80()
{
    g_0000000141EBB710 = MakeSimdPairConstants(
        MakeSimdPair(_mm_castsi128_ps(_mm_set1_epi32((int)0xFFFFFFFF)), _mm_castsi128_ps(_mm_set1_epi32(1))),
        MakeSimdPair(_mm_castsi128_ps(_mm_set1_epi32((int)0xFFFFFFFF)), _mm_castsi128_ps(_mm_set1_epi32(1))));
}
