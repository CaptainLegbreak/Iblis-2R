// A dynamic initializer: a range, from -1 to 1 in every lane, with a mask of ones behind each end.
// It stands for the compiler-made initializer of that global.
#include <emmintrin.h>

struct Vector_140056CF0
{
    __m128 v;

    explicit Vector_140056CF0(const __m128& a) : v(a) {}
};
struct Range_140056CF0
{
    Vector_140056CF0 tMin;                  // 0x00
    Vector_140056CF0 tMinMask;              // 0x10
    Vector_140056CF0 tMax;                  // 0x20
    Vector_140056CF0 tMaxMask;              // 0x30
};
extern Range_140056CF0 g_0000000141DCC540;   // 0x0000000141DCC540

static inline __m128 Splat_140056CF0(int n) { return _mm_castsi128_ps(_mm_set1_epi32(n)); }

// 0x0000000140056CF0
void sub_0000000140056CF0()
{
    const Vector_140056CF0 vOnes(Splat_140056CF0(1));
    const Vector_140056CF0 vOne(Splat_140056CF0(0x3F800000));
    const Vector_140056CF0 vMinusOne(Splat_140056CF0((int)0xBF800000));
    g_0000000141DCC540 = Range_140056CF0{ Vector_140056CF0(vMinusOne.v), Vector_140056CF0(vOnes.v), Vector_140056CF0(vOne.v), Vector_140056CF0(vOnes.v) };
}
