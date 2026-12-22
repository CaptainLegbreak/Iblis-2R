// iblis: fp:fast
#include <emmintrin.h>

struct sub_0000000141032140_Pair
{
    void* pFirst;                   // +0x00
    void* pSecond;                  // +0x08
};
sub_0000000141032140_Pair sub_0000000141032140();   // 0x0000000141032140

struct View_141032150;
void sub_0000000141032BD0(View_141032150* pThis, int nPending);   // 0x0000000141032BD0

union Rect_141032150
{
    int a[4];
    sub_0000000141032140_Pair tPair;
};

struct View_141032150
{
    char aPad00[8];
    Rect_141032150 tSource;         // 0x08
    Rect_141032150 tScaled;         // 0x18
    float fScale;                   // 0x28
    int bKeepSource;                // 0x2C
    char aPad30[0x38];
    int nPending;                   // 0x68
};

// Applies any pending change, then sets the scaled rect to the source rect divided by the scale (truncated to ints);
// with no scale both rects are cleared, the source one only when it isn't kept.
// 0x0000000141032150
void sub_0000000141032150(View_141032150* pThis)
{
    int nPending = pThis->nPending;
    if (nPending)
    {
        sub_0000000141032BD0(pThis, nPending);
        pThis->nPending = 0;
    }
    float fScale = pThis->fScale;
    if (fScale != 0.0f)
    {
        float fInverse = 1.0f / fScale;
        __m128 v;
        v.m128_f32[0] = (float)pThis->tSource.a[0] * fInverse;
        v.m128_f32[1] = (float)pThis->tSource.a[1] * fInverse;
        v.m128_f32[2] = (float)pThis->tSource.a[2] * fInverse;
        v.m128_f32[3] = (float)pThis->tSource.a[3] * fInverse;
        _mm_storeu_ps(reinterpret_cast<float*>(pThis->tScaled.a), _mm_castsi128_ps(_mm_cvttps_epi32(v)));
        return;
    }
    pThis->tScaled.tPair = sub_0000000141032140();
    if (!pThis->bKeepSource)
        pThis->tSource.tPair = sub_0000000141032140();
}
