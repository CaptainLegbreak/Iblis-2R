union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
    unsigned long long m128_u64[2];
};

extern "C" void _mm_storeu_ps(float* pDest, __m128 vValue);
extern "C" __m128 _mm_load_ps(const float* pSource);
#pragma intrinsic(_mm_storeu_ps)
#pragma intrinsic(_mm_load_ps)

struct sub_000000014087D880_Matrix
{
    __m128 aRows[4];
};

struct sub_000000014087D880_Source
{
    char unk0x00[0x40];                     // +0x00
    sub_000000014087D880_Matrix tMatrix;    // +0x40
};

struct sub_000000014087D880_Target
{
    char unk0x00[0x260];                    // +0x00
    float aMatrix[16];                      // +0x260
};

// 0x000000014087D880
void sub_000000014087D880(void* pUnused, const sub_000000014087D880_Source* pSource, void* pUnused2, sub_000000014087D880_Target** ppTarget)
{
    float* pDest = (*ppTarget)->aMatrix;
    _mm_storeu_ps(pDest + 0, _mm_load_ps(pSource->tMatrix.aRows[0].m128_f32));
    _mm_storeu_ps(pDest + 4, _mm_load_ps(pSource->tMatrix.aRows[1].m128_f32));
    _mm_storeu_ps(pDest + 8, _mm_load_ps(pSource->tMatrix.aRows[2].m128_f32));
    _mm_storeu_ps(pDest + 12, _mm_load_ps(pSource->tMatrix.aRows[3].m128_f32));
}
