typedef union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
    unsigned __int64 m128_u64[2];
} __m128;

extern "C" __m128 _mm_set_ss(float fValue);
extern "C" __m128 _mm_max_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_min_ss(__m128 a, __m128 b);
extern "C" float _mm_cvtss_f32(__m128 a);

struct D2Object140EFAA40Strc
{
    char pad0x00[0x78];
    float fValue;                       // 0x78
};

// 0x0000000140EFAA40
void sub_0000000140EFAA40(D2Object140EFAA40Strc* pObject, float fValue)
{
    pObject->fValue = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(1.0f), _mm_max_ss(_mm_set_ss(-1.0f), _mm_set_ss(fValue))));
}
