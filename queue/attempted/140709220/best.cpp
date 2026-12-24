// Damps each weighted particle's position toward its previous position: an implicit spring step with stiffness and
// damping rates (clamped to a quarter of the particle rate, in radians) over the active particle range. The same loop
// is written for both values of the mode.
union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 a);
extern "C" __m128 _mm_set_ps1(float f);
extern "C" __m128 _mm_sub_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_add_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_mul_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_rcp_ps(__m128 a);

extern const __m128 g_00000001415780F0;   // 0x00000001415780F0

struct Particles_140709220
{
    char unk000[8];
    float* pWeights;   // 0x008
    float* pRates;   // 0x010
    char unk018[0xDC - 0x18];
    short nEnd;   // 0x0DC
    char unk0DE[4];
    short nStart;   // 0x0E2
    char unk0E4[0xF2 - 0xE4];
    short nMode;   // 0x0F2
    char unk0F4[0x108 - 0xF4];
    float* pPositions;   // 0x108
    char unk110[0x10];
    float* pVelocities;   // 0x120
    char unk128[0x18];
    float* pPrevious;   // 0x140
    char unk148[0x330 - 0x148];
    float fStrength;   // 0x330
    float fRate;   // 0x334

    void sub_0000000140709220(float fStiffness, float fDamping, float fBias);
};

static __forceinline float Min_140709220(float a, float b)
{
    return a < b ? a : b;
}

// 0x0000000140709220
void Particles_140709220::sub_0000000140709220(float fStiffness, float fDamping, float fBias)
{
    if (fStiffness < 1.1920929e-07f && fDamping < 1.1920929e-07f)
        return;
    float fScale = fStrength;
    if (fScale == 0.0f)
        return;
    float fLimit = fRate * 0.25f;
    const __m128 vScale = _mm_set_ps1(fScale);
    const __m128 vStiffness = _mm_set_ps1(Min_140709220(fStiffness, fLimit) * 6.2831855f);
    const __m128 vDamping = _mm_set_ps1(Min_140709220(fDamping, fLimit) * 6.2831855f);
    const __m128 vBias = _mm_set_ps1(fBias + fBias);
    int i = nStart;
    if (nMode > 0)
    {
        for (; i < nEnd; ++i)
        {
            if (pWeights[i] != 0.0f)
            {
                __m128 vVelocity = _mm_loadu_ps(pVelocities + i * 4);
                __m128 t = _mm_add_ps(_mm_mul_ps(_mm_set_ps1(pRates[i]), vDamping), vStiffness);
                __m128 tt = _mm_mul_ps(_mm_mul_ps(t, t), vScale);
                __m128 r = _mm_rcp_ps(_mm_add_ps(_mm_mul_ps(_mm_add_ps(_mm_mul_ps(t, vBias), tt), vScale), g_00000001415780F0));
                __m128 d = _mm_sub_ps(_mm_loadu_ps(pPositions + i * 4), *(const __m128*)(pPrevious + i * 4));
                __m128 k = _mm_mul_ps(tt, r);
                __m128 u = _mm_mul_ps(r, vVelocity);
                _mm_storeu_ps(pPositions + i * 4, _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_sub_ps(u, _mm_mul_ps(d, k)), vVelocity), vScale), *(const __m128*)(pPositions + i * 4)));
            }
        }
    }
    else
    {
        for (; i < nEnd; ++i)
        {
            if (pWeights[i] != 0.0f)
            {
                __m128 vVelocity = _mm_loadu_ps(pVelocities + i * 4);
                __m128 t = _mm_add_ps(_mm_mul_ps(_mm_set_ps1(pRates[i]), vDamping), vStiffness);
                __m128 tt = _mm_mul_ps(_mm_mul_ps(t, t), vScale);
                __m128 r = _mm_rcp_ps(_mm_add_ps(_mm_mul_ps(_mm_add_ps(_mm_mul_ps(t, vBias), tt), vScale), g_00000001415780F0));
                __m128 d = _mm_sub_ps(_mm_loadu_ps(pPositions + i * 4), *(const __m128*)(pPrevious + i * 4));
                __m128 k = _mm_mul_ps(tt, r);
                __m128 u = _mm_mul_ps(r, vVelocity);
                _mm_storeu_ps(pPositions + i * 4, _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_sub_ps(u, _mm_mul_ps(d, k)), vVelocity), vScale), *(const __m128*)(pPositions + i * 4)));
            }
        }
    }
}
