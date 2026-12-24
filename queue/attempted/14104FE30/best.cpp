#include <emmintrin.h>

extern const unsigned char g_00000001415EA3C8[16];   // 0x00000001415EA3C8

struct Params_14104FE30
{
    char pad00[0x14];
    float fOffset;                          // 0x14
    float fScale;                           // 0x18
};

struct Triangle_14104FE30
{
    float aValues[9];
};

struct Mesh_14104FE30
{
    Params_14104FE30* pParams;              // 0x00
    char pad08[8];
    const float* pValues;                   // 0x10, nine floats per triangle
    const unsigned int* pLists;             // 0x18, a count then that many triangle numbers
};

struct Key_14104FE30
{
    char pad00[8];
    unsigned int nList;                     // 0x08
};

inline float IntToFloat_14104FE30(const int* pValue)
{
    return _mm_cvtss_f32(_mm_cvtepi32_ps(_mm_castps_si128(_mm_load_ss((const float*)pValue))));
}

// Counts the listed triangles with a corner below the interpolated level and those with a corner above it, then blends
// the two areas of the level's segment by those counts.
// 0x000000014104FE30
float sub_000000014104FE30(const Mesh_14104FE30* pMesh, const Key_14104FE30* pKey, float fT, unsigned int nIndex,
                           const float* pBase, const float* pSlope)
{
    int nBelow = 0;
    int nAbove = 0;
    const float* pS = pSlope + nIndex;
    __m128 tLevel = _mm_set_ss(pS[0] * fT + pBase[nIndex]);
    tLevel = _mm_shuffle_ps(tLevel, tLevel, 0);
    const Triangle_14104FE30* pTriangles = (const Triangle_14104FE30*)(pMesh->pValues + nIndex);
    const unsigned int* pList = pMesh->pLists + pKey->nList;
    unsigned int nCount = *pList++;
    for (unsigned long long n = nCount; n; --n)
    {
        const float* p = pTriangles[*pList++].aValues;
        __m128 v = _mm_movelh_ps(_mm_unpacklo_ps(_mm_load_ss(&p[0]), _mm_load_ss(&p[3])), _mm_unpacklo_ps(_mm_load_ss(&p[6]), tLevel));
        unsigned int nMask = g_00000001415EA3C8[(unsigned int)_mm_movemask_ps(_mm_cmplt_ps(v, tLevel))];
        nBelow += nMask & 1;
        nAbove += nMask >> 1;
    }
    float fSum = (pS[1] + pS[2]) * pS[0];
    float fProduct = pS[1] * pS[2];
    float fLow = fSum * (1.0f - fT) + fProduct;
    float fHigh = fSum * fT + fProduct;
    return (fHigh * IntToFloat_14104FE30(&nBelow) + fLow * IntToFloat_14104FE30(&nAbove)) * pMesh->pParams->fScale + pMesh->pParams->fOffset;
}
