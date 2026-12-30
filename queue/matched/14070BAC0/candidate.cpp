#include <emmintrin.h>

static const __m128 g_0000000141577F70 = { 0.0f, 0.0f, 0.0f, 0.0f };         // 0x0000000141577F70
static const __m128 g_00000001415780D0 = { 1.17549435e-35f, 1.17549435e-35f, 1.17549435e-35f, 1.17549435e-35f };   // 0x00000001415780D0
static const __m128 g_0000000141577EB0 = { 0.5f, 0.5f, 0.5f, 0.5f };         // 0x0000000141577EB0
static const __m128 g_0000000141578140 = { 0.0f, 0.0f, 0.0f, 0.0f };         // 0x0000000141578140

struct Cloth_14070BAC0
{
    char aUnk0x000[0x08];                   // 0x000
    float* pInvMasses;                      // 0x008
    char aUnk0x010[0xC8];                   // 0x010
    float fRate;                            // 0x0D8
    short nParticles;                       // 0x0DC
    char aUnk0x0DE[0x04];                   // 0x0DE
    short nFixed;                           // 0x0E2
    char aUnk0x0E4[0x3C];                   // 0x0E4
    __m128* pVelocities;                    // 0x120
    char aUnk0x128[0x08];                   // 0x128
    __m128* pNormals;                       // 0x130
    char aUnk0x138[0xA8];                   // 0x138
    __m128 vRotation;                       // 0x1E0
    char aUnk0x1F0[0xBC];                   // 0x1F0
    float fSelfWind;                        // 0x2AC
    float fDrag;                            // 0x2B0
    float fLift;                            // 0x2B4
    char aUnk0x2B8[0x68];                   // 0x2B8
    __m128 vVelocity;                       // 0x320
};

inline __m128 Splat(float f) { return _mm_set1_ps(f); }
inline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, 0); }
inline __m128 DotScalar(__m128 a, __m128 b)
{
    __m128 v = _mm_mul_ps(a, b);
    __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, t);
    t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(v, t);
}
inline __m128 Dot(__m128 a, __m128 b) { return SplatX(DotScalar(a, b)); }
inline __m128 Cross(__m128 a, __m128 b)
{
    const __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 c = _mm_sub_ps(_mm_mul_ps(a, b1), _mm_mul_ps(a1, b));
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}
inline bool IsZero(__m128 v) { return _mm_movemask_ps(_mm_cmpeq_ps(v, g_0000000141577F70)) == 15; }
inline bool IsLess(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmplt_ps(a, b)) == 15; }
inline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
inline __m128 Abs(__m128 v)
{
    const __m128i vZero = _mm_setzero_si128();
    return _mm_and_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_cmpeq_epi32(vZero, vZero), 1)), v);
}
// a where vLeft is greater than vRight, b elsewhere.
inline __m128 SelectGreater(__m128 vLeft, __m128 vRight, __m128 a, __m128 b)
{
    const __m128 vMask = _mm_cmplt_ps(vRight, vLeft);
    return _mm_or_ps(_mm_and_ps(vMask, a), _mm_andnot_ps(vMask, b));
}
inline __m128 Normalize(__m128 v)
{
    const __m128 t = DotScalar(v, v);
    return _mm_mul_ps(SplatX(_mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(t))), v);
}
inline __m128 NormalizeEstimate(__m128 v, __m128 vSquared)
{
    const __m128 vHalf = g_0000000141577EB0;
    const __m128 vEstimate = _mm_rsqrt_ps(vSquared);
    const __m128 vError = _mm_sub_ps(vHalf, _mm_mul_ps(_mm_mul_ps(vHalf, vSquared), _mm_mul_ps(vEstimate, vEstimate)));
    return _mm_mul_ps(_mm_add_ps(_mm_mul_ps(vError, vEstimate), vEstimate), v);
}
inline __m128 InverseRotate(__m128 q, __m128 v)
{
    __m128 t = _mm_add_ps(Cross(v, q), _mm_mul_ps(_mm_shuffle_ps(q, q, _MM_SHUFFLE(3, 3, 3, 3)), v));
    t = Cross(t, q);
    return _mm_add_ps(v, _mm_add_ps(t, t));
}

// Blows a wind at a cloth: every free particle gets the drag and the lift that the air's speed past it gives.
// 0x000000014070BAC0
void sub_000000014070BAC0(Cloth_14070BAC0* pThis, const __m128* pStep, const __m128* pWind)
{
    if (0.0f >= pThis->fSelfWind && 0.0f >= pThis->fDrag && IsZero(Dot(*pWind, *pWind)))
        return;
    const float fTime = 1.0f / pThis->fRate;
    const __m128 vLift = Splat(pThis->fLift);
    const __m128 vAir = _mm_add_ps(_mm_mul_ps(InverseRotate(pThis->vRotation, pThis->vVelocity), Splat(pThis->fSelfWind)), *pWind);
    const __m128 vDrag = Splat(pThis->fDrag);
    const __m128 vScale = _mm_mul_ps(Splat(0.0173440687f * fTime), *pStep);
    const __m128 vMaxSpeed = Splat(13.1233597f);
    const __m128 vMaxSquared = _mm_mul_ps(vMaxSpeed, vMaxSpeed);
    for (int i = pThis->nFixed; i < pThis->nParticles; ++i)
    {
        if (pThis->pInvMasses[i] == 0.0f)
            continue;
        __m128 vVelocity = pThis->pVelocities[i];
        vVelocity = SelectGreater(Dot(vVelocity, vVelocity), vMaxSquared, _mm_mul_ps(Normalize(vVelocity), vMaxSpeed), vVelocity);
        const __m128 vRelative = _mm_sub_ps(_mm_mul_ps(vVelocity, vDrag), vAir);
        const __m128 vSquared = Dot(vRelative, vRelative);
        if (IsLess(vSquared, g_00000001415780D0))
            continue;
        const __m128 vDirection = NormalizeEstimate(vRelative, vSquared);
        __m128 vNormal = pThis->pNormals[i];
        const __m128 vCosine = Dot(vNormal, vDirection);
        const __m128 vForce = _mm_mul_ps(_mm_mul_ps(vSquared, vScale), Abs(vCosine));
        vNormal = SelectGreater(vCosine, g_0000000141578140, vNormal, Negate(vNormal));
        const __m128 vSide = Cross(Cross(vNormal, vDirection), vDirection);
        const __m128 vPush = _mm_mul_ps(_mm_sub_ps(_mm_mul_ps(vSide, vLift), vDirection), vForce);
        pThis->pVelocities[i] = _mm_add_ps(pThis->pVelocities[i], vPush);
    }
}
