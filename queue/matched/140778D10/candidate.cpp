// 0x0000000140778D10  skins a range of vertex positions with up to four bone matrices each, or copies them when the
// mesh has no bones

#include <xmmintrin.h>

const __m128 g_0000000141659EC0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141659EC0

struct BoneMatrix_140778D10
{
    __m128 r0;
    __m128 r1;
    __m128 r2;
    __m128 r3;
};

struct Skin_140778D10
{
    __m128* pPositions;                 // 0x00
    unsigned char pad08[0x48];
    __m128* pWeights;                   // 0x50
    short (*pBones)[4];                 // 0x58
    unsigned char pad60[0x7C];
    short nEnd;                         // 0xDC
    unsigned char padDE[0x4];
    short nStart;                       // 0xE2
    unsigned char padE4[0xE];
    short nBoneCount;                   // 0xF2
    unsigned char padF4[0x4C];
    __m128* pSkinned;                   // 0x140
    unsigned char pad148[0x28];
    BoneMatrix_140778D10* pMatrices;    // 0x170
};

static inline __m128 Transform_140778D10(const BoneMatrix_140778D10& m, __m128 x, __m128 y, __m128 z)
{
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(x, m.r0), m.r3), _mm_mul_ps(y, m.r1)), _mm_mul_ps(z, m.r2));
}

// 0x0000000140778D10
void sub_0000000140778D10(Skin_140778D10* pSkin)
{
    if (pSkin->nBoneCount > 0)
    {
        for (int i = pSkin->nStart; i < pSkin->nEnd; ++i)
        {
            BoneMatrix_140778D10* pMatrices = pSkin->pMatrices;
            __m128 w = pSkin->pWeights[i];
            const short* pBones = pSkin->pBones[i];
            const BoneMatrix_140778D10& m0 = pMatrices[pBones[0]];
            const BoneMatrix_140778D10& m1 = pMatrices[pBones[1]];
            const BoneMatrix_140778D10& m2 = pMatrices[pBones[2]];
            const BoneMatrix_140778D10& m3 = pMatrices[pBones[3]];
            __m128 p = pSkin->pPositions[i];
            __m128 x = _mm_shuffle_ps(p, p, 0x00);
            __m128 y = _mm_shuffle_ps(p, p, 0x55);
            __m128 z = _mm_shuffle_ps(p, p, 0xAA);
            __m128 r = _mm_add_ps(_mm_mul_ps(Transform_140778D10(m0, x, y, z), _mm_shuffle_ps(w, w, 0x00)), g_0000000141659EC0);
            r = _mm_add_ps(r, _mm_mul_ps(Transform_140778D10(m1, x, y, z), _mm_shuffle_ps(w, w, 0x55)));
            r = _mm_add_ps(r, _mm_mul_ps(Transform_140778D10(m2, x, y, z), _mm_shuffle_ps(w, w, 0xAA)));
            r = _mm_add_ps(r, _mm_mul_ps(Transform_140778D10(m3, x, y, z), _mm_shuffle_ps(w, w, 0xFF)));
            pSkin->pSkinned[i] = r;
        }
    }
    else
    {
        for (int i = pSkin->nStart; i < pSkin->nEnd; ++i)
            pSkin->pSkinned[i] = pSkin->pPositions[i];
    }
}
