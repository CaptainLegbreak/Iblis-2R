// A dynamic initializer: a range from zero to +infinity in every lane, with a mask of ones between.
// It stands for the compiler-made initializer of that global.
#include <emmintrin.h>

struct Vector_140056C30
{
    __m128 v;

    explicit Vector_140056C30(const __m128& a) : v(a) {}
};
struct Range_140056C30
{
    Vector_140056C30 tMin;                  // 0x00
    Vector_140056C30 tMinMask;              // 0x10
    Vector_140056C30 tMax;                  // 0x20
    Vector_140056C30 tMaxMask;              // 0x30
};
extern Range_140056C30 g_0000000141DCC500;   // 0x0000000141DCC500

static inline __m128 Splat_140056C30(int n) { return _mm_castsi128_ps(_mm_set1_epi32(n)); }

// 0x0000000140056C30
void sub_0000000140056C30()
{
    const Vector_140056C30 vInfinity(Splat_140056C30(0x7F800000));
    const Vector_140056C30 vZero(_mm_setzero_ps());
    const Vector_140056C30 vOnes(Splat_140056C30(1));
    g_0000000141DCC500 = Range_140056C30{ Vector_140056C30(vZero.v), Vector_140056C30(vOnes.v), Vector_140056C30(vInfinity.v), Vector_140056C30(vZero.v) };
}
