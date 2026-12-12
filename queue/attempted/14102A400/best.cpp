union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
struct __declspec(intrin_type) __declspec(align(16)) __m128d
{
    double m128d_f64[2];
};
extern "C" __m128 _mm_setzero_ps();
extern "C" __m128 _mm_unpacklo_ps(__m128 tA, __m128 tB);
extern "C" __m128d _mm_castps_pd(__m128 tValue);
extern "C" void _mm_store_sd(double* pTarget, __m128d tValue);
extern "C" __m128 _mm_set_ss(float fValue);

struct sub_000000014102A400_Vec2
{
    float x;
    float y;
};

struct sub_000000014102A400_Shape
{
    float fRadiusSq;
    sub_000000014102A400_Vec2 vCenter;
    int nWord;
    float aPad10[3];
    float fExtra;
};

// 0x000000014102A400
void sub_000000014102A400(sub_000000014102A400_Shape* pShape, float fRadius)
{
    float fRadiusSq = fRadius * fRadius;
    __m128 vZero = _mm_unpacklo_ps(_mm_setzero_ps(), _mm_setzero_ps());
    _mm_store_sd(reinterpret_cast<double*>(&pShape->vCenter), _mm_castps_pd(vZero));
    pShape->fRadiusSq = fRadiusSq;
    volatile int nZero = 0;
    pShape->nWord = nZero;
    pShape->fExtra = 0.0f;
}
