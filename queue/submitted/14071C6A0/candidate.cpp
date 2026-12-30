#include <xmmintrin.h>

template<class T> inline const T& Min(const T& a, const T& b) { return b > a ? a : b; }
inline float GetW(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 3, 3, 3))); }
inline float Dot3(__m128 a, __m128 b)
{
    const __m128 v = _mm_mul_ps(a, b);
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    return _mm_cvtss_f32(_mm_add_ps(_mm_add_ps(x, y), z));
}
// A convex solid: a point inside and the planes around it.
struct Polytope_14071C6A0
{
    __m128 vCenter;                         // 0x00
    char aUnk0x10[8];                       // 0x10
    const __m128* pPlanes;                  // 0x18
    char aUnk0x20[0x14];                    // 0x20
    int nPlanes;                            // 0x34
};

// The distance from the centre to the nearest plane.
// 0x000000014071C6A0
float sub_000000014071C6A0(const Polytope_14071C6A0* pPolytope)
{
    float fNearest = 3.402823466e+38f;
    for (int i = 0; i < pPolytope->nPlanes; ++i)
    {
        const float fDistance = GetW(pPolytope->pPlanes[i]) - Dot3(pPolytope->pPlanes[i], pPolytope->vCenter);
        fNearest = Min(fNearest, fDistance);
    }
    return fNearest;
}
