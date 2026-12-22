// Grows a box to take in another box: per-lane minimum of the lower corners and maximum of the upper corners.
union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

struct __m64_bits
{
    unsigned long long m64_u64;
};
typedef __m64_bits __m64;

extern "C" __m128 _mm_setzero_ps();
extern "C" __m128 _mm_loadl_pi(__m128 tValue, const __m64* pSource);
extern "C" __m128 _mm_load_ss(const float* pSource);
extern "C" __m128 _mm_and_ps(__m128 tA, __m128 tB);
extern "C" __m128 _mm_movelh_ps(__m128 tA, __m128 tB);
extern "C" __m128 _mm_min_ps(__m128 tA, __m128 tB);
extern "C" __m128 _mm_max_ps(__m128 tA, __m128 tB);
extern "C" __m128 _mm_loadu_ps(const float* pSource);
extern "C" void _mm_storeu_ps(float* pDest, __m128 tValue);

extern const __m128 g_00000001416CEAE0;   // 0x00000001416CEAE0

struct sub_0000000140F156E0_Vec3
{
    float x, y, z;
};

struct sub_0000000140F156E0_Bounds
{
    sub_0000000140F156E0_Vec3 vMin;   // +0x00
    sub_0000000140F156E0_Vec3 vMax;   // +0x0C
};

struct sub_0000000140F156E0_Owner
{
    char unk0x00[0x38];
    float aMin[4];   // +0x38
    float aMax[4];   // +0x48
};

inline __m128 sub_0000000140F156E0_Load(const sub_0000000140F156E0_Vec3* pSource)
{
    __m128 vXY = _mm_loadl_pi(_mm_setzero_ps(), reinterpret_cast<const __m64*>(pSource));
    __m128 vZ = _mm_and_ps(_mm_load_ss(&pSource->z), g_00000001416CEAE0);
    return _mm_movelh_ps(vXY, vZ);
}

// 0x0000000140F156E0
void sub_0000000140F156E0(sub_0000000140F156E0_Owner* pThis, const sub_0000000140F156E0_Bounds* pBounds)
{
    __m128 vMin = sub_0000000140F156E0_Load(&pBounds->vMin);
    __m128 vMax = sub_0000000140F156E0_Load(&pBounds->vMax);
    __m128 vBoxMin = _mm_loadu_ps(pThis->aMin);
    [&]() -> void
    {
        __m128 vBoxMax = _mm_loadu_ps(pThis->aMax);
        vBoxMin = _mm_min_ps(vBoxMin, vMin);
        vBoxMax = _mm_max_ps(vBoxMax, vMax);
        _mm_storeu_ps(pThis->aMin, vBoxMin);
        _mm_storeu_ps(pThis->aMax, vBoxMax);
    }();
}
