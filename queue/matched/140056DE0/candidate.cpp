// A dynamic initializer: a range, from 0x80000000 to 0xFFFFFFFF in every lane, with a mask of ones behind each end.
// It stands for the compiler-made initializer of that global.
#include <emmintrin.h>

struct Vector_140056DE0
{
    __m128 v;

    explicit Vector_140056DE0(const __m128& a) : v(a) {}
};
struct Range_140056DE0
{
    Vector_140056DE0 tMin;                  // 0x00
    Vector_140056DE0 tMinMask;              // 0x10
    Vector_140056DE0 tMax;                  // 0x20
    Vector_140056DE0 tMaxMask;              // 0x30
};
extern Range_140056DE0 g_0000000141DCC6C0;   // 0x0000000141DCC6C0

static inline __m128 Splat_140056DE0(int n) { return _mm_castsi128_ps(_mm_set1_epi32(n)); }

// 0x0000000140056DE0
void sub_0000000140056DE0()
{
    const Vector_140056DE0 vOnes(Splat_140056DE0(1));
    const Vector_140056DE0 vEnd(Splat_140056DE0(-1));
    const Vector_140056DE0 vStart(Splat_140056DE0((int)0x80000000));
    g_0000000141DCC6C0 = Range_140056DE0{ Vector_140056DE0(vStart.v), Vector_140056DE0(vOnes.v), Vector_140056DE0(vEnd.v), Vector_140056DE0(vOnes.v) };
}
