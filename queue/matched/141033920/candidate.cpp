#include <xmmintrin.h>

struct Scalar_141033920
{
    float fValue;

    Scalar_141033920() {}
    Scalar_141033920(float f) : fValue(f) {}
};

static __forceinline float Min(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// The smaller of the two.
// 0x0000000141033920
Scalar_141033920 sub_0000000141033920(const Scalar_141033920& tA, const Scalar_141033920& tB)
{
    return Scalar_141033920(Min(tA.fValue, tB.fValue));
}
