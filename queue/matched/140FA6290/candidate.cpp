#include <xmmintrin.h>

struct Vec4_140FA6290 { __m128 v; };
extern float g_0000000142531E90;   // 0x0000000142531E90

// 0x0000000140FA6290
Vec4_140FA6290 sub_0000000140FA6290()
{
    Vec4_140FA6290 tResult;
    tResult.v = _mm_set1_ps(g_0000000142531E90);
    return tResult;
}
