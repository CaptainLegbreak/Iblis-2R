// A dynamic initializer: an unbounded range, from -infinity to +infinity in every lane, with a mask of ones behind each end.
// It stands for the compiler-made initializer of that global.
#include <emmintrin.h>

struct Vector_140056B90
{
    __m128 v;

    explicit Vector_140056B90(const __m128& a) : v(a) {}
};
struct Range_140056B90
{
    Vector_140056B90 tMin;                  // 0x00
    Vector_140056B90 tMinMask;              // 0x10
    Vector_140056B90 tMax;                  // 0x20
    Vector_140056B90 tMaxMask;              // 0x30
};
extern Range_140056B90 g_0000000141DCC580;   // 0x0000000141DCC580

static inline __m128 Splat_140056B90(int n) { return _mm_castsi128_ps(_mm_set1_epi32(n)); }

// 0x0000000140056B90
void sub_0000000140056B90()
{
    const Vector_140056B90 vOnes(Splat_140056B90(1));
    const Vector_140056B90 vInfinity(Splat_140056B90(0x7F800000));
    const Vector_140056B90 vMinusInfinity(Splat_140056B90((int)0xFF800000));
    g_0000000141DCC580 = Range_140056B90{ Vector_140056B90(vMinusInfinity.v), Vector_140056B90(vOnes.v), Vector_140056B90(vInfinity.v), Vector_140056B90(vOnes.v) };
}
