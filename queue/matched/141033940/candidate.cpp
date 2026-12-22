#include <xmmintrin.h>

struct Scalar_141033940
{
    float fValue;

    Scalar_141033940() {}
    Scalar_141033940(float f) : fValue(f) {}
};

static __forceinline float Max(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// The larger of the two.
// 0x0000000141033940
Scalar_141033940 sub_0000000141033940(const Scalar_141033940& tA, const Scalar_141033940& tB)
{
    return Scalar_141033940(Max(tA.fValue, tB.fValue));
}
