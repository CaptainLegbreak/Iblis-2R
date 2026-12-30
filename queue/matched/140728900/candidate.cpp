#include <emmintrin.h>

static const __m128 g_0000000141578640 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141578640
static const __m128 g_0000000141578630 = { 0.5f, 0.5f, 0.5f, 0.5f };   // 0x0000000141578630
extern const float g_0000000141735578;   // 0x0000000141735578

inline float GetX(__m128 v) { return _mm_cvtss_f32(v); }
inline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, 0); }
inline __m128 Cross(__m128 a, __m128 b)
{
    const __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 c = _mm_sub_ps(_mm_mul_ps(a, b1), _mm_mul_ps(a1, b));
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}
inline __m128 DotScalar(__m128 a, __m128 b)
{
    __m128 v = _mm_mul_ps(a, b);
    __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, t);
    t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(v, t);
}
inline bool IsZeroSafe3(__m128 v) { return GetX(DotScalar(v, v)) > g_0000000141735578; }

struct HullVertex_140728AB0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    char aUnk0x10[0x20];                    // 0x10
    __m128 vPosition;                       // 0x30
};
struct HullEdge_140728900
{
    void* p00;                              // 0x00
    HullVertex_140728AB0* pOrigin;          // 0x08
    char aUnk0x10[0x10];                    // 0x10
    HullEdge_140728900* pNext;              // 0x20
};
struct HullFace_140728900
{
    void* p00;                              // 0x00
    HullEdge_140728900* pEdge;              // 0x08
    char aUnk0x10[0x10];                    // 0x10
    HullFace_140728900* pNext;              // 0x20
    char aUnk0x28[0x28];                    // 0x28
    __m128 vArea;                           // 0x50
};
struct HullBuilder_14072B980
{
    char aUnk0x000[0x48];                   // 0x000
    HullFace_140728900* pFaces;             // 0x048
    char aUnk0x050[0xC30];                  // 0x050
    __m128 vCenter;                         // 0xC80
    char aUnk0xC90[0x14];                   // 0xC90
    float fArea;                            // 0xCA4
    float fVolume;                          // 0xCA8
};

// Works out the hull's surface, its volume and its centre of mass.
// 0x0000000140728900
void sub_0000000140728900(HullBuilder_14072B980* pBuilder)
{
    __m128 vVolume = g_0000000141578640;
    __m128 vCenter = g_0000000141578640;
    pBuilder->fArea = 0.0f;
    for (HullFace_140728900* pFace = pBuilder->pFaces; pFace; pFace = pFace->pNext)
    {
        HullEdge_140728900* const pFirst = pFace->pEdge;
        HullEdge_140728900* pEdge = pFirst;
        const __m128 a = pEdge->pOrigin->vPosition;
        pEdge = pEdge->pNext;
        __m128 b = pEdge->pOrigin->vPosition;
        pEdge = pEdge->pNext;
        do
        {
            const __m128 c = pEdge->pOrigin->vPosition;
            const __m128 vNormal = Cross(_mm_sub_ps(b, a), _mm_sub_ps(c, a));
            const __m128 vSum = _mm_add_ps(_mm_add_ps(a, b), c);
            const __m128 vCC = _mm_mul_ps(c, vSum);
            const __m128 vBB = _mm_mul_ps(b, _mm_add_ps(a, b));
            const __m128 vSquares = _mm_add_ps(_mm_add_ps(_mm_mul_ps(a, a), vBB), vCC);
            vVolume = _mm_add_ps(vVolume, _mm_mul_ps(SplatX(vNormal), SplatX(vSum)));
            vCenter = _mm_add_ps(vCenter, _mm_mul_ps(vNormal, vSquares));
            b = c;
            pEdge = pEdge->pNext;
        } while (pEdge != pFirst);
        pBuilder->fArea += GetX(pFace->vArea);
    }
    const __m128 vSixth = _mm_set1_ps(0.166666672f);
    vVolume = _mm_mul_ps(vVolume, vSixth);
    vCenter = _mm_mul_ps(vCenter, _mm_mul_ps(_mm_mul_ps(g_0000000141578630, g_0000000141578630), vSixth));
    pBuilder->fVolume = GetX(vVolume);
    if (IsZeroSafe3(vVolume))
    {
        pBuilder->vCenter = _mm_div_ps(vCenter, vVolume);
        return;
    }
    pBuilder->vCenter = g_0000000141578640;
}
