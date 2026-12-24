#include <xmmintrin.h>

// The area of a cone, base and side: pi * r * (r + sqrt(r * r + h * h)).
// 0x000000014105E030
float sub_000000014105E030(float fRadius, float fHeight)
{
    const float fSide = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fRadius * fRadius + fHeight * fHeight)));
    return fRadius * 3.14159265f * (fSide + fRadius);
}
