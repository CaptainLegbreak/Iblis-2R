union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; unsigned long long m128_u64[2]; };
extern "C" __m128 _mm_set_ps1(float f);
extern "C" __m128 _mm_mul_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_add_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_mul_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned int imm);
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" __m128 _mm_set_ss(float f);

struct Panel_14058B1F0
{
    char _unk0x00[0x60];
    __m128 vAxis;                                    // +0x60
    char _unk0x70[0xF0];
    bool bDirty;                                     // +0x160
    bool bStale;                                     // +0x161
};

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
Panel_14058B1F0* sub_0000000140801220();   // 0x0000000140801220
void sub_00000001408674C0(Panel_14058B1F0* pCamera);   // 0x00000001408674C0
extern const float g_0000000141579F80[4];   // 0x0000000141579F80
extern const __m128 g_0000000141579ED0;   // 0x0000000141579ED0

// Scales the panel's axis by its dot product with the masked splat of fValue, times 4 (the fallback vector without a panel).
// 0x000000014085F640
__m128 sub_000000014085F640(float fValue)
{
    sub_00000001407EA880();
    if (sub_0000000140801220())
    {
        __m128 vValue = _mm_mul_ps(_mm_set_ps1(fValue), g_0000000141579ED0);
        sub_00000001407EA880();
        Panel_14058B1F0* pCamera = sub_0000000140801220();
        if (pCamera->bStale)
            sub_00000001408674C0(pCamera);
        __m128 vDot = _mm_mul_ps(pCamera->vAxis, vValue);
        vDot = _mm_add_ps(vDot, _mm_shuffle_ps(vDot, vDot, 0xB1));
        vDot = _mm_add_ps(_mm_shuffle_ps(vDot, vDot, 0x4E), vDot);
        vDot = _mm_mul_ss(vDot, _mm_set_ss(4.0f));
        return _mm_mul_ps(_mm_shuffle_ps(vDot, vDot, 0), pCamera->vAxis);
    }
    return _mm_loadu_ps(g_0000000141579F80);
}
