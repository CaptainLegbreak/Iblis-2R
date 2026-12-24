#include <xmmintrin.h>

struct Scalar_140FAF650
{
    float fValue;

    Scalar_140FAF650() {}
    Scalar_140FAF650(float f) : fValue(f) {}
};

static __forceinline float Min(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// The smaller of the two.
// 0x0000000140FAF650
Scalar_140FAF650 sub_0000000140FAF650(const Scalar_140FAF650& tA, const Scalar_140FAF650& tB)
{
    return Scalar_140FAF650(Min(tA.fValue, tB.fValue));
}
