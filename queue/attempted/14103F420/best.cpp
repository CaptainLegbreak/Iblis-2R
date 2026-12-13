typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
extern "C" __m128 _mm_set_ps1(float f);
extern "C" __m128 _mm_mul_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 v);

struct Samples_14103F420
{
    float* pValues;         // 0x00
    unsigned int nCount;    // 0x08
};

struct Vector4_14103F420
{
    float a[4];
};

void sub_0000000141040030(Vector4_14103F420* pSum, const Samples_14103F420* pSamples);   // 0x0000000141040030
// iblis: differs writes the sum vector to pSum and reads the samples from rdx (the generated declaration in 14103F4F0 only knows the first argument)

// Sets pOut to the average of the samples: their sum scaled by 1 / count.
// 0x000000014103F420
Vector4_14103F420* sub_000000014103F420(Vector4_14103F420* pOut, const Samples_14103F420* pSamples)
{
    Vector4_14103F420 tSum;
    sub_0000000141040030(&tSum, pSamples);
    _mm_storeu_ps(pOut->a, _mm_mul_ps(_mm_loadu_ps(tSum.a), _mm_set_ps1(1.0f / (float)pSamples->nCount)));
    return pOut;
}
