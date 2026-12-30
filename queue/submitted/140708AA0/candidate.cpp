#include <xmmintrin.h>

struct Transform_1406F1550
{
    __m128 vX;                              // 0x00
    __m128 vY;                              // 0x10
    __m128 vZ;                              // 0x20
    __m128 vPosition;                       // 0x30
};
struct Bones_140708AA0
{
    short a[4];                             // 0x00
};
struct Cloth_140708AA0
{
    const __m128* pRestPositions;           // 0x000
    const float* pInvMasses;                // 0x008
    char aUnk0x010[8];                      // 0x010
    const __m128* pRestNormals;             // 0x018
    char aUnk0x020[8];                      // 0x020
    const short* pLevels;                   // 0x028
    char aUnk0x030[0x20];                   // 0x030
    const __m128* pWeights;                 // 0x050
    const Bones_140708AA0* pBones;          // 0x058
    char aUnk0x060[0x7C];                   // 0x060
    short nParticles;                       // 0x0DC
    char aUnk0x0DE[4];                      // 0x0DE
    short nFirst;                           // 0x0E2
    char aUnk0x0E4[0xC];                    // 0x0E4
    short nMaxLevel;                        // 0x0F0
    short nBones;                           // 0x0F2
    char aUnk0x0F4[0x14];                   // 0x0F4
    __m128* pPositions;                     // 0x108
    char aUnk0x110[0x60];                   // 0x110
    const Transform_1406F1550* pBoneTransforms;   // 0x170
    char aUnk0x178[0x10];                   // 0x178
    const float* pLevelDistances;           // 0x188
    __m128* pSkinPositions;                 // 0x190
    __m128* pSkinNormals;                   // 0x198
    char aUnk0x1A0[0x124];                  // 0x1A0
    float fBackstop;                        // 0x2C4
};
static const __m128 g_00000001415780F0 = { 1.0f, 1.0f, 1.0f, 1.0f };   // 0x00000001415780F0
static const __m128 g_0000000141578140 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141578140
static const __m128 g_0000000141578150 = { 1.1920929e-07f, 1.1920929e-07f, 1.1920929e-07f, 1.1920929e-07f };   // 0x0000000141578150

inline __m128 Splat(float f) { return _mm_set1_ps(f); }
inline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0)); }
inline __m128 SplatY(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)); }
inline __m128 SplatZ(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)); }
inline __m128 SplatW(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 3, 3, 3)); }
inline __m128 DotScalar(__m128 a, __m128 b)
{
    const __m128 v = _mm_mul_ps(a, b);
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    const __m128 z = _mm_shuffle_ps(y, y, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(_mm_add_ss(v, y), z);
}
inline __m128 Dot(__m128 a, __m128 b) { return SplatX(DotScalar(a, b)); }
inline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
inline void Add(__m128& p, const __m128& v) { p = _mm_add_ps(p, v); }
inline __m128 Clamp(__m128 v, __m128 a, __m128 b) { return _mm_max_ps(a, _mm_min_ps(v, b)); }
inline __m128 TransformPoint(const Transform_1406F1550& t, __m128 v)
{
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 r = _mm_add_ps(_mm_mul_ps(x, t.vX), t.vPosition);
    r = _mm_add_ps(r, _mm_mul_ps(y, t.vY));
    return _mm_add_ps(r, _mm_mul_ps(z, t.vZ));
}
inline __m128 Rotate(const Transform_1406F1550& t, __m128 v)
{
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 r = _mm_mul_ps(x, t.vX);
    r = _mm_add_ps(_mm_mul_ps(y, t.vY), r);
    return _mm_add_ps(_mm_mul_ps(z, t.vZ), r);
}
// Makes v about one long.
inline __m128 NormalizeFast(__m128 v)
{
    const __m128 vSquare = _mm_add_ps(Dot(v, v), g_0000000141578150);
    return _mm_mul_ps(v, _mm_rsqrt_ps(vSquare));
}

// Keeps the particles of a cloth from sinking behind the skin that they start from: each one is pushed out along the
// skin's normal, and where the skin has bones, its place and normal are worked out from those first.
// 0x0000000140708AA0
void sub_0000000140708AA0(Cloth_140708AA0* pThis)
{
    if (1.1920929e-07f > pThis->fBackstop && pThis->nMaxLevel > 0)
        return;
    const __m128 vOne = g_00000001415780F0;
    const __m128 vZero = g_0000000141578140;
    const __m128 vStiffness = Clamp(Splat(pThis->fBackstop), vZero, vOne);
    if (pThis->nBones > 0)
    {
        for (int i = pThis->nFirst; i < pThis->nParticles; ++i)
        {
            if (pThis->pInvMasses[i] == 0.0f)
                continue;
            const int nLevel = pThis->pLevels[i];
            const __m128 vDistance = Splat(pThis->pLevelDistances[nLevel]);
            __m128 vPosition = pThis->pPositions[i];
            __m128 vNormal = g_0000000141578140;
            const __m128 vWeights = pThis->pWeights[i];
            const int nBone0 = pThis->pBones[i].a[0];
            const int nBone1 = pThis->pBones[i].a[1];
            const int nBone2 = pThis->pBones[i].a[2];
            const int nBone3 = pThis->pBones[i].a[3];
            const __m128 vWeight0 = SplatX(vWeights);
            const __m128 vWeight1 = SplatY(vWeights);
            const __m128 vWeight2 = SplatZ(vWeights);
            const __m128 vWeight3 = SplatW(vWeights);
            __m128 vSkin = g_0000000141578140;
            const __m128 vRestPosition = pThis->pRestPositions[i];
            Add(vSkin, _mm_mul_ps(vWeight0, TransformPoint(pThis->pBoneTransforms[nBone0], vRestPosition)));
            Add(vSkin, _mm_mul_ps(vWeight1, TransformPoint(pThis->pBoneTransforms[nBone1], vRestPosition)));
            Add(vSkin, _mm_mul_ps(vWeight2, TransformPoint(pThis->pBoneTransforms[nBone2], vRestPosition)));
            Add(vSkin, _mm_mul_ps(vWeight3, TransformPoint(pThis->pBoneTransforms[nBone3], vRestPosition)));
            const __m128 vRestNormal = pThis->pRestNormals[i];
            Add(vNormal, _mm_mul_ps(vWeight0, Rotate(pThis->pBoneTransforms[nBone0], vRestNormal)));
            Add(vNormal, _mm_mul_ps(vWeight1, Rotate(pThis->pBoneTransforms[nBone1], vRestNormal)));
            Add(vNormal, _mm_mul_ps(vWeight2, Rotate(pThis->pBoneTransforms[nBone2], vRestNormal)));
            Add(vNormal, _mm_mul_ps(vWeight3, Rotate(pThis->pBoneTransforms[nBone3], vRestNormal)));
            const __m128 vPlace = vSkin;
            vNormal = NormalizeFast(vNormal);
            const __m128 vOut = _mm_sub_ps(vPosition, vPlace);
            const __m128 vDepth = _mm_sub_ps(Dot(vOut, vNormal), vDistance);
            const __m128 vPush = _mm_max_ps(g_0000000141578140, _mm_mul_ps(Negate(vStiffness), vDepth));
            Add(vPosition, _mm_mul_ps(vPush, vNormal));
            pThis->pPositions[i] = vPosition;
            pThis->pSkinPositions[i] = vPlace;
            pThis->pSkinNormals[i] = vNormal;
        }
        return;
    }
    for (int i = pThis->nFirst; i < pThis->nParticles; ++i)
    {
        if (pThis->pInvMasses[i] == 0.0f)
            continue;
        __m128 vPosition = pThis->pPositions[i];
        const __m128 vPlace = pThis->pRestPositions[i];
        const __m128 vNormal = pThis->pRestNormals[i];
        const int nLevel = pThis->pLevels[i];
        const __m128 vDistance = Splat(pThis->pLevelDistances[nLevel]);
        const __m128 vOut = _mm_sub_ps(vPosition, vPlace);
        const __m128 vDepth = _mm_sub_ps(Dot(vOut, vNormal), vDistance);
        const __m128 vPush = _mm_max_ps(g_0000000141578140, _mm_mul_ps(Negate(vStiffness), vDepth));
        Add(vPosition, _mm_mul_ps(vPush, vNormal));
        pThis->pPositions[i] = vPosition;
        pThis->pSkinPositions[i] = vPlace;
        pThis->pSkinNormals[i] = vNormal;
    }
}
