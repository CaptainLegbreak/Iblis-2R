// A dynamic initializer: a range from -infinity to zero in every lane, with a mask of ones between.
// It stands for the compiler-made initializer of that global.
#include <emmintrin.h>

struct Vector_140056C60
{
    __m128 v;

    explicit Vector_140056C60(const __m128& a) : v(a) {}
};
struct Range_140056C60
{
    Vector_140056C60 tMin;                  // 0x00
    Vector_140056C60 tMinMask;              // 0x10
    Vector_140056C60 tMax;                  // 0x20
    Vector_140056C60 tMaxMask;              // 0x30
};
extern Range_140056C60 g_0000000141DCC5C0;   // 0x0000000141DCC5C0

static inline __m128 Splat_140056C60(int n) { return _mm_castsi128_ps(_mm_set1_epi32(n)); }

// 0x0000000140056C60
void sub_0000000140056C60()
{
    const Vector_140056C60 vZero(_mm_setzero_ps());
    const Vector_140056C60 vOnes(Splat_140056C60(1));
    const Vector_140056C60 vMinusInfinity(Splat_140056C60((int)0xFF800000));
    g_0000000141DCC5C0 = Range_140056C60{ Vector_140056C60(vMinusInfinity.v), Vector_140056C60(vOnes.v), Vector_140056C60(vZero.v), Vector_140056C60(vZero.v) };
}
