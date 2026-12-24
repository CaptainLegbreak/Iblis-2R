#include <xmmintrin.h>

struct Vec4_140FA6270 { __m128 v; };
extern float g_0000000141F78F58;   // 0x0000000141F78F58

// 0x0000000140FA6270
Vec4_140FA6270 sub_0000000140FA6270()
{
    Vec4_140FA6270 tResult;
    tResult.v = _mm_set1_ps(g_0000000141F78F58);
    return tResult;
}
