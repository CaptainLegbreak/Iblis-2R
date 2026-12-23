// iblis: fp:fast
#include <emmintrin.h>
extern const __m128 g_00000001416CEAE0;   // 0x00000001416CEAE0
extern const __m128 g_0000000141D38320;   // 0x0000000141D38320
void sub_0000000140805AE0(unsigned int* pDest, const unsigned int* pPattern, unsigned int nCount);   // 0x0000000140805AE0

struct Float3_141003EA0
{
    float x;
    float y;
    float z;
};
struct Vertex_141003EA0
{
    Float3_141003EA0 tFirst;                // 0x00
    Float3_141003EA0 tSecond;               // 0x0C
};
__forceinline __m128 Load_141003EA0(const Float3_141003EA0* p)
{
    return _mm_movelh_ps(_mm_loadl_pi(_mm_setzero_ps(), (const __m64*)p), _mm_and_ps(_mm_load_ss(&p->z), g_00000001416CEAE0));
}
__forceinline void Store_141003EA0(Float3_141003EA0* p, __m128 v)
{
    _mm_storel_pi((__m64*)p, v);
    _mm_store_ss(&p->z, _mm_movehl_ps(v, v));
}

// The values that are written, a fixed number of bytes apart; one value for all when that number is zero.
struct Out_141003EA0
{
    Float3_141003EA0* pData;                // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline Float3_141003EA0* End() const
    {
        return (Float3_141003EA0*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(Float3_141003EA0)));
    }
};
struct Particles_141003EA0
{
    char unk000[0xC8];
    const float* pWeights;                  // 0x0C8
    char unk0D0[0xD4 - 0xD0];
    unsigned int nWeightStride;             // 0x0D4
    char unk0D8[0x110 - 0xD8];
    float fScale;                           // 0x110
};
struct Mesh_141003EA0
{
    char unk00[0x68];
    const Vertex_141003EA0* pVertices;      // 0x68
};
struct Indices_141003EA0
{
    char unk00[0x10];
    Mesh_141003EA0* pMesh;                  // 0x10
    const unsigned int* pIndices;           // 0x18
    char unk20[0x28 - 0x20];
    int nIndex;                             // 0x28
};
struct Arg_141003EA0
{
    Particles_141003EA0* pParticles;        // 0x00
    Indices_141003EA0* pIndices;            // 0x08
};

// Writes each particle's value of the two its vertex has: the second one, or a mix by the particle's weight when there are
// weights.
// 0x0000000141003EA0
void sub_0000000141003EA0(const Out_141003EA0* pOut, const Arg_141003EA0* pArg)
{
    const Particles_141003EA0* const pParticles = pArg->pParticles;
    const unsigned int nWeightStride = pParticles->nWeightStride;
    const bool bMix = nWeightStride != 0 || *pParticles->pWeights != 0.0f;
    const Indices_141003EA0* const pSource = pArg->pIndices;
    Float3_141003EA0* p = pOut->pData;
    const unsigned int* pIndex = pSource->pIndices;
    Float3_141003EA0* const pEnd = pOut->End();
    const Vertex_141003EA0* const pVertices = pSource->pMesh->pVertices;
    if (!bMix)
    {
        const int nIndex = pSource->nIndex;
        if (nIndex >= 0)
        {
            sub_0000000140805AE0((unsigned int*)p, (const unsigned int*)&pVertices[(unsigned int)nIndex].tSecond, pOut->nCount);
            return;
        }
        while (p < pEnd)
        {
            Store_141003EA0(p, Load_141003EA0(&pVertices[*pIndex++].tSecond));
            p = (Float3_141003EA0*)((char*)p + pOut->nStride);
        }
        return;
    }
    const float* pWeight = pParticles->pWeights;
    unsigned int nLast = 0xFFFFFFFF;
    const float fInverse = pParticles->fScale > 1.0e-12f ? 1.0f / pParticles->fScale : 0.0f;
    __m128 vFirst = g_0000000141D38320;
    __m128 vSecond = g_0000000141D38320;
    while (p < pEnd)
    {
        const unsigned int nIndex = *pIndex;
        if (nIndex != nLast)
        {
            nLast = nIndex;
            vSecond = Load_141003EA0(&pVertices[nIndex].tSecond);
            vFirst = Load_141003EA0(&pVertices[nIndex].tFirst);
        }
        const __m128 vWeight = _mm_set1_ps(*pWeight * fInverse);
        Store_141003EA0(p, _mm_add_ps(_mm_mul_ps(_mm_sub_ps(vFirst, vSecond), vWeight), vSecond));
        ++pIndex;
        pWeight = (const float*)((const char*)pWeight + nWeightStride);
        p = (Float3_141003EA0*)((char*)p + pOut->nStride);
    }
}
