#include <xmmintrin.h>

struct Vec4_14102A540 { __m128 v; };
extern float g_0000000142068548;   // 0x0000000142068548

// 0x000000014102A540
Vec4_14102A540 sub_000000014102A540()
{
    Vec4_14102A540 tResult;
    tResult.v = _mm_set1_ps(g_0000000142068548);
    return tResult;
}
