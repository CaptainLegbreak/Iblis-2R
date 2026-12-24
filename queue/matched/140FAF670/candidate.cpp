#include <xmmintrin.h>

struct Scalar_140FAF670
{
    float fValue;

    Scalar_140FAF670() {}
    Scalar_140FAF670(float f) : fValue(f) {}
};

static __forceinline float Max(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// The larger of the two.
// 0x0000000140FAF670
Scalar_140FAF670 sub_0000000140FAF670(const Scalar_140FAF670& tA, const Scalar_140FAF670& tB)
{
    return Scalar_140FAF670(Max(tA.fValue, tB.fValue));
}
