#include <emmintrin.h>

// A view of floats: the data and its count.
struct FloatView_1410D7800
{
    float* pData;                           // 0x00
    unsigned int nCount;                    // 0x08
};

struct Sampler_1410D7800;

void sub_000000014107AA00(Sampler_1410D7800* pSampler, FloatView_1410D7800* pView, float* pScale, int nFirst,
                          float* pValue, int nSecond, int nMode, unsigned int nCount);   // 0x000000014107AA00

// The default scale.
extern float g_0000000141D38380;   // 0x0000000141D38380

struct Owner_1410D7800
{
    char unk0x00[0x88];
    Sampler_1410D7800* pSampler;            // 0x88
};

// Truncates every float of the view to an int in place (eight at a time while the data is 16-byte aligned).
inline void TruncateToInts_1410D7800(float* pData, unsigned int nCount)
{
    float* p = pData;
    float* pEnd = pData + nCount;
    if (!((unsigned long long)p & 0xF))
    {
        for (; p <= pEnd - 8; p += 8)
        {
            _mm_storeu_si128((__m128i*)p, _mm_cvttps_epi32(_mm_load_ps(p)));
            _mm_storeu_si128((__m128i*)(p + 4), _mm_cvttps_epi32(_mm_load_ps(p + 4)));
        }
    }
    for (; p < pEnd; ++p)
        _mm_store_ss(p, _mm_castsi128_ps(_mm_cvttps_epi32(_mm_load_ss(p))));
}

// Fills the view through the sampler with the given value and the default scale, then truncates the results to ints.
// 0x00000001410D7800
void sub_00000001410D7800(Owner_1410D7800* pOwner, unsigned int nValue, FloatView_1410D7800* pView, int nMode)
{
    FloatView_1410D7800 tView = { pView->pData, pView->nCount };
    float fScale = g_0000000141D38380;
    float fValue = (float)nValue;
    sub_000000014107AA00(pOwner->pSampler, &tView, &fScale, 0, &fValue, 0, nMode, tView.nCount);
    TruncateToInts_1410D7800(pView->pData, pView->nCount);
}
