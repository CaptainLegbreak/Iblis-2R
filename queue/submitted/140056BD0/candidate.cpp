// A dynamic initializer: an unbounded range, from -infinity to +infinity in every lane, with zeroes behind each end.
// It stands for the compiler-made initializer of that global.
#include <emmintrin.h>

struct Vector_140056BD0
{
    __m128 v;

    explicit Vector_140056BD0(const __m128& a) : v(a) {}
};
struct Range_140056BD0
{
    Vector_140056BD0 tMin;                  // 0x00
    Vector_140056BD0 tMinMask;              // 0x10
    Vector_140056BD0 tMax;                  // 0x20
    Vector_140056BD0 tMaxMask;              // 0x30
};
extern Range_140056BD0 g_0000000141DCC380;   // 0x0000000141DCC380

static inline __m128 Splat_140056BD0(int n) { return _mm_castsi128_ps(_mm_set1_epi32(n)); }

// 0x0000000140056BD0
void sub_0000000140056BD0()
{
    const Vector_140056BD0 vOnes(_mm_setzero_ps());
    const Vector_140056BD0 vInfinity(Splat_140056BD0(0x7F800000));
    const Vector_140056BD0 vMinusInfinity(Splat_140056BD0((int)0xFF800000));
    g_0000000141DCC380 = Range_140056BD0{ Vector_140056BD0(vMinusInfinity.v), Vector_140056BD0(vOnes.v), Vector_140056BD0(vInfinity.v), Vector_140056BD0(vOnes.v) };
}
