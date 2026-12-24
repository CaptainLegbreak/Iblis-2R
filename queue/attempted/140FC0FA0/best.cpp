#include <xmmintrin.h>
struct Vector4_140FC0FA0
{
    float v[4];
};
Vector4_140FC0FA0* sub_0000000140ED8840(Vector4_140FC0FA0* pResult, const Vector4_140FC0FA0* pA, const Vector4_140FC0FA0* pB); // 0x140ED8840
Vector4_140FC0FA0* sub_0000000140ED8890(Vector4_140FC0FA0* pResult, const Vector4_140FC0FA0* pA, const Vector4_140FC0FA0* pB); // 0x140ED8890

inline float Saturate_140FC0FA0(float f)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(1.0f), _mm_max_ss(_mm_setzero_ps(), _mm_set_ss(f))));
}

// 0x140FC0FA0
void sub_0000000140FC0FA0(const Vector4_140FC0FA0* pFrom, const Vector4_140FC0FA0* pTo, float fStart, float fEnd,
                          Vector4_140FC0FA0* pMin, Vector4_140FC0FA0* pMax)
{
    __m128 vFrom = _mm_loadu_ps(pFrom->v);
    float fS0 = Saturate_140FC0FA0(fStart);
    float fS1 = Saturate_140FC0FA0(fEnd);
    __m128 vDelta = _mm_sub_ps(_mm_loadu_ps(pTo->v), vFrom);
    Vector4_140FC0FA0 tFirst;
    Vector4_140FC0FA0 tSecond;
    _mm_storeu_ps(tFirst.v, _mm_add_ps(_mm_mul_ps(_mm_set1_ps(fS0), vDelta), vFrom));
    _mm_storeu_ps(tSecond.v, _mm_add_ps(_mm_mul_ps(_mm_set1_ps(fS1), vDelta), vFrom));
    Vector4_140FC0FA0 tResult;
    *pMin = *sub_0000000140ED8840(&tResult, &tFirst, &tSecond);
    *pMax = *sub_0000000140ED8890(&tResult, &tFirst, &tSecond);
}
