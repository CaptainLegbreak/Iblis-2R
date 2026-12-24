union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; };
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 a);
extern "C" __m128 _mm_min_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_max_ps(__m128 a, __m128 b);
#pragma intrinsic(_mm_loadu_ps, _mm_storeu_ps, _mm_min_ps, _mm_max_ps)

struct Bounds_140E91400 { char pad[0x38]; float vMin[4]; float vMax[4]; };

// 0x0000000140E91400
void sub_0000000140E91400(Bounds_140E91400* p, const Bounds_140E91400* o)
{
    __m128 oMin = _mm_loadu_ps(o->vMin);
    __m128 vMin = _mm_loadu_ps(p->vMin);
    __m128 vMax = _mm_loadu_ps(p->vMax);
    _mm_storeu_ps(p->vMin, _mm_min_ps(vMin, oMin));
    _mm_storeu_ps(p->vMax, _mm_max_ps(vMax, _mm_loadu_ps(o->vMax)));
}
