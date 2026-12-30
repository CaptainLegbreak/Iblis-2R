#include <emmintrin.h>

extern const __m128 g_0000000141578620;   // 0x0000000141578620
extern const __m128 g_00000001415782B0;   // 0x00000001415782B0

inline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
inline __m128 Abs(__m128 v)
{
    const __m128i vZero = _mm_setzero_si128();
    const __m128i vMask = _mm_srli_epi32(_mm_cmpeq_epi32(vZero, vZero), 1);
    return _mm_and_ps(_mm_castsi128_ps(vMask), v);
}
inline bool IsZeroOrLess(__m128 v) { return _mm_movemask_ps(_mm_cmple_ps(v, g_00000001415782B0)) == 15; }
inline bool AllLess(__m128 a, __m128 b) { return (_mm_movemask_ps(_mm_cmplt_ps(a, b)) & 7) == 7; }

struct HullVertex_140728AB0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    char aUnk0x10[0x20];                    // 0x10
    __m128 vPosition;                       // 0x30
    void* p40;                              // 0x40
    bool bDropped;                          // 0x48
    char aUnk0x49[7];                       // 0x49
};
struct HullBuilder_14072B980
{
    char aUnk0x000[8];                      // 0x000
    HullVertex_140728AB0* pVertices;        // 0x008
    int nVertices;                          // 0x010
};

// Drops the vertices that lie closer to another one than the tolerance allows.
// 0x0000000140728AB0
void sub_0000000140728AB0(HullBuilder_14072B980* pBuilder, const __m128* pRelative, const __m128* pAbsolute)
{
    if (!pBuilder->nVertices)
        return;
    __m128 vMin = g_0000000141578620;
    __m128 vMax = Negate(g_0000000141578620);
    for (int i = 0; i < pBuilder->nVertices; ++i)
    {
        vMin = _mm_min_ps(vMin, pBuilder->pVertices[i].vPosition);
        vMax = _mm_max_ps(vMax, pBuilder->pVertices[i].vPosition);
    }
    const __m128 vExtent = _mm_sub_ps(vMax, vMin);
    if (IsZeroOrLess(*pRelative) && IsZeroOrLess(*pAbsolute))
        return;
    const __m128 vTolerance = _mm_max_ps(_mm_mul_ps(*pRelative, vExtent), *pAbsolute);
    for (int i = 0; i < pBuilder->nVertices; ++i)
    {
        if (pBuilder->pVertices[i].bDropped)
            continue;
        const __m128 vPosition = pBuilder->pVertices[i].vPosition;
        for (int j = i + 1; j < pBuilder->nVertices; ++j)
        {
            if (pBuilder->pVertices[j].bDropped)
                continue;
            const __m128 vOther = pBuilder->pVertices[j].vPosition;
            if (AllLess(Abs(_mm_sub_ps(vOther, vPosition)), vTolerance))
                pBuilder->pVertices[j].bDropped = true;
        }
    }
    int nLeft = 0;
    for (int i = 0; i < pBuilder->nVertices; ++i)
    {
        if (!pBuilder->pVertices[i].bDropped)
        {
            pBuilder->pVertices[nLeft] = pBuilder->pVertices[i];
            ++nLeft;
        }
    }
    pBuilder->nVertices = nLeft;
}
