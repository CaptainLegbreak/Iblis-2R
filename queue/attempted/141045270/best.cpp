#include <xmmintrin.h>
struct Vector4_141045270
{
    float v[4];
};
Vector4_141045270* sub_0000000140F5CB70(Vector4_141045270* pResult, const Vector4_141045270* pA, const Vector4_141045270* pB); // 0x140F5CB70
Vector4_141045270* sub_0000000140F5CBC0(Vector4_141045270* pResult, const Vector4_141045270* pA, const Vector4_141045270* pB); // 0x140F5CBC0

inline float Saturate_141045270(float f)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(1.0f), _mm_max_ss(_mm_setzero_ps(), _mm_set_ss(f))));
}

// 0x141045270
void sub_0000000141045270(const Vector4_141045270* pFrom, const Vector4_141045270* pTo, float fStart, float fEnd,
                          Vector4_141045270* pMin, Vector4_141045270* pMax)
{
    __m128 vFrom = _mm_loadu_ps(pFrom->v);
    float fS0 = Saturate_141045270(fStart);
    float fS1 = Saturate_141045270(fEnd);
    __m128 vDelta = _mm_sub_ps(_mm_loadu_ps(pTo->v), vFrom);
    Vector4_141045270 tFirst;
    Vector4_141045270 tSecond;
    _mm_storeu_ps(tFirst.v, _mm_add_ps(_mm_mul_ps(_mm_set1_ps(fS0), vDelta), vFrom));
    _mm_storeu_ps(tSecond.v, _mm_add_ps(_mm_mul_ps(_mm_set1_ps(fS1), vDelta), vFrom));
    Vector4_141045270 tResult;
    *pMin = *sub_0000000140F5CB70(&tResult, &tFirst, &tSecond);
    *pMax = *sub_0000000140F5CBC0(&tResult, &tFirst, &tSecond);
}
