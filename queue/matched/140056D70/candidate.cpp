// A dynamic initializer: a range, from the smallest to the largest integer in every lane, with a mask of ones behind each end.
// It stands for the compiler-made initializer of that global.
#include <emmintrin.h>

struct Vector_140056D70
{
    __m128 v;

    explicit Vector_140056D70(const __m128& a) : v(a) {}
};
struct Range_140056D70
{
    Vector_140056D70 tMin;                  // 0x00
    Vector_140056D70 tMinMask;              // 0x10
    Vector_140056D70 tMax;                  // 0x20
    Vector_140056D70 tMaxMask;              // 0x30
};
extern Range_140056D70 g_0000000141DCC3C0;   // 0x0000000141DCC3C0

static inline __m128 Splat_140056D70(int n) { return _mm_castsi128_ps(_mm_set1_epi32(n)); }

// 0x0000000140056D70
void sub_0000000140056D70()
{
    const Vector_140056D70 vOnes(Splat_140056D70(1));
    const Vector_140056D70 vLargest(Splat_140056D70(0x7FFFFFFF));
    const Vector_140056D70 vSmallest(Splat_140056D70((int)0x80000000));
    g_0000000141DCC3C0 = Range_140056D70{ Vector_140056D70(vSmallest.v), Vector_140056D70(vOnes.v), Vector_140056D70(vLargest.v), Vector_140056D70(vOnes.v) };
}
