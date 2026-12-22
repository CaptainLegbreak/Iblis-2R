#include <xmmintrin.h>

struct Vec4_14102A560 { __m128 v; };
extern float g_00000001426219F0;   // 0x00000001426219F0

// 0x000000014102A560
Vec4_14102A560 sub_000000014102A560()
{
    Vec4_14102A560 tResult;
    tResult.v = _mm_set1_ps(g_00000001426219F0);
    return tResult;
}
