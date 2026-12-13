// Resets a spring to a new stiffness and mode.
union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

union __declspec(intrin_type) __declspec(align(8)) __m64
{
    unsigned long long m64_u64;
};

union __declspec(intrin_type) __declspec(align(16)) __m128d
{
    double m128d_f64[2];
};

extern "C" __m128 _mm_set_ss(float fValue);
extern "C" __m128 _mm_load_ss(const float* pValue);
extern "C" __m128d _mm_castps_pd(__m128 tValue);
extern "C" void _mm_store_sd(double* pDest, __m128d tValue);
extern "C" __m128 _mm_unpacklo_ps(__m128 tLow, __m128 tHigh);
extern "C" void _mm_storel_pi(__m64* pDest, __m128 tValue);

struct Vec2_14102A280
{
    Vec2_14102A280() {}
    Vec2_14102A280(float fX, float fY) : fX(fX), fY(fY) {}

    float fX;
    float fY;
};

union State_14102A280
{
    float fValue;
    int nValue;
};

struct Spring_14102A280
{
    float fStiffness;
    float fInverse;
    Vec2_14102A280 tVelocity;
    State_14102A280 tState;
    char aPad14[0xC];
    void* pTarget;
    char aPad28[0x3C];
    int nMode;

    void Reset(float fRate, int nNewMode);
};

// 0x000000014102A280
void Spring_14102A280::Reset(float fRate, int nNewMode)
{
    char aGuard[4];
    (void)aGuard;
    volatile int nFresh = 0;
    float fZeroX = 0.0f;
    float fZeroY = 0.0f;
    nMode = nNewMode;
    fStiffness = fRate * fRate;
    fInverse = 1.0f / fRate;
    _mm_store_sd((double*)&tVelocity, _mm_castps_pd(_mm_unpacklo_ps(_mm_load_ss(&fZeroX), _mm_load_ss(&fZeroY))));
    tState.nValue = nFresh;
    pTarget = nullptr;
}
