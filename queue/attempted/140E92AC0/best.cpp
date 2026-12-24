// Fast sine and cosine of the first lane of a vector, in turns scaled by the global factor: each is the parabolic
// approximation y = 4t - 4t|t| refined by 0.224 * (y|y| - y) + y, with t folded into [-1, 1]; cosine is the sine a
// quarter turn on. The other lanes of the input pass through to both outputs.
#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001415E6C10;   // 0x00000001415E6C10  -0.0f x4 (sign bits)
extern const __m128 g_00000001415E6780;   // 0x00000001415E6780  0.25f x4
extern const __m128 g_00000001415E6790;   // 0x00000001415E6790  -1.0f x4
extern const __m128 g_00000001415E67D0;   // 0x00000001415E67D0  -4.0f x4
extern const __m128 g_00000001415E6BF0;   // 0x00000001415E6BF0  0x7FFFFFFF x4 (abs mask)
extern const __m128 g_00000001415E67A0;   // 0x00000001415E67A0  0.224f x4
extern float g_0000000141C378E0;          // 0x0000000141C378E0

static __forceinline __m128 ParabolicSin_0000000140E92AC0(__m128 vTurns, __m128 vSignMask, __m128 vMinusOne,
    __m128 vMinusFour, __m128 vAbsMask, __m128 vRefine)
{
    __m128 vSign = _mm_and_ps(vSignMask, vTurns);
    __m128 vT = _mm_sub_ss(vTurns, _mm_cvtepi32_ps(_mm_cvttps_epi32(vTurns)));
    vT = _mm_xor_ps(vT, vSign);
    vT = _mm_add_ss(vT, vT);
    vT = _mm_add_ss(vT, vMinusOne);
    vT = _mm_xor_ps(vT, vSign);
    __m128 vY = _mm_mul_ss(vT, vMinusFour);
    vY = _mm_sub_ss(vY, _mm_mul_ss(_mm_and_ps(vAbsMask, vT), vY));
    __m128 vR = _mm_sub_ss(_mm_mul_ss(_mm_and_ps(vAbsMask, vY), vY), vY);
    return _mm_add_ss(_mm_mul_ss(vR, vRefine), vY);
}

// 0x0000000140E92AC0
void sub_0000000140E92AC0(const float* pIn, float* pSin, float* pCos)
{
    __m128 vSignMask = g_00000001415E6C10;
    __m128 vQuarterTurn = g_00000001415E6780;
    __m128 vMinusOne = g_00000001415E6790;
    __m128 vMinusFour = g_00000001415E67D0;
    __m128 vAbsMask = g_00000001415E6BF0;
    __m128 vRefine = g_00000001415E67A0;
    __m128 vTurns = _mm_mul_ss(_mm_loadu_ps(pIn), _mm_load_ss(&g_0000000141C378E0));
    __m128 vQuarter = _mm_add_ss(vTurns, vQuarterTurn);
    _mm_storeu_ps(pSin, ParabolicSin_0000000140E92AC0(vTurns, vSignMask, vMinusOne, vMinusFour, vAbsMask, vRefine));
    _mm_storeu_ps(pCos, ParabolicSin_0000000140E92AC0(vQuarter, vSignMask, vMinusOne, vMinusFour, vAbsMask, vRefine));
}
