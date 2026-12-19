union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; unsigned long long m128_u64[2]; };
extern "C" __m128 _mm_set_ps1(float f);
extern "C" __m128 _mm_mul_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_add_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_mul_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned int imm);
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" __m128 _mm_set_ss(float f);

struct Panel_1405FA020
{
    char _unk0x00[0x60];
    __m128 vAxis;                                    // +0x60
    char _unk0x70[0xF0];
    bool bDirty;                                     // +0x160
    bool bStale;                                     // +0x161
};

struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
Panel_1405FA020* sub_0000000140872460();   // 0x0000000140872460
void sub_00000001408D89C0(Panel_1405FA020* pCamera);   // 0x00000001408D89C0
extern const float g_000000014165BD20[4];   // 0x000000014165BD20
extern const __m128 g_000000014165BC80;   // 0x000000014165BC80

// Scales the panel's axis by its dot product with the masked splat of fValue, times 4 (the fallback vector without a panel).
// 0x00000001408D0B40
__m128 sub_00000001408D0B40(float fValue)
{
    sub_000000014085BA30();
    if (sub_0000000140872460())
    {
        __m128 vValue = _mm_mul_ps(_mm_set_ps1(fValue), g_000000014165BC80);
        sub_000000014085BA30();
        Panel_1405FA020* pCamera = sub_0000000140872460();
        if (pCamera->bStale)
            sub_00000001408D89C0(pCamera);
        __m128 vDot = _mm_mul_ps(pCamera->vAxis, vValue);
        vDot = _mm_add_ps(vDot, _mm_shuffle_ps(vDot, vDot, 0xB1));
        vDot = _mm_add_ps(_mm_shuffle_ps(vDot, vDot, 0x4E), vDot);
        vDot = _mm_mul_ss(vDot, _mm_set_ss(4.0f));
        return _mm_mul_ps(_mm_shuffle_ps(vDot, vDot, 0), pCamera->vAxis);
    }
    return _mm_loadu_ps(g_000000014165BD20);
}
