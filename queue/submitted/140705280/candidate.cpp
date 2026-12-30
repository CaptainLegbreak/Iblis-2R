#include <emmintrin.h>
#include <math.h>

struct Matrix_1407055B0
{
    __m128 vX;                              // 0x00
    __m128 vY;                              // 0x10
    __m128 vZ;                              // 0x20
};
struct Matrix_1406F26B0
{
    __m128 vX;                              // 0x00
    __m128 vY;                              // 0x10
    __m128 vZ;                              // 0x20
    __m128 vW;                              // 0x30
};
struct Pose_140705280
{
    __m128 vPosition;                       // 0x00
    __m128 vRotation;                       // 0x10
};
// How a shape that a cloth collides with is made.
struct ShapeDef_140705280
{
    Pose_140705280 tPose;                   // 0x00
    __m128 vScale;                          // 0x20
    float fRadius0;                         // 0x30
    float fRadius1;                         // 0x34
    float fLength;                          // 0x38
    float fFriction;                        // 0x3C
    short nBone;                            // 0x40
    unsigned char nFlags;                   // 0x42
};
struct Shape_140705280
{
    Pose_140705280 tLocal;                  // 0x000
    Matrix_1407055B0 tFrame0;              // 0x020
    Matrix_1407055B0 tFrame1;              // 0x050
    Matrix_1406F26B0 tMatrix0;             // 0x080
    Matrix_1406F26B0 tMatrix1;             // 0x0C0
    Matrix_1406F26B0 tMatrix2;             // 0x100
    char aUnk0x140[0x20];                   // 0x140
    __m128 vScale;                          // 0x160
    __m128 vInvScale;                       // 0x170
    __m128 vSize;                           // 0x180, both radii, half the length and the friction
    __m128 vSlope;                          // 0x190, sine and tangent of the side's angle
    short nBone;                            // 0x1A0
    int nType;                              // 0x1A4
    int nFlags;                             // 0x1A8
};
extern const Matrix_1407055B0 g_00000001415C3630;   // 0x00000001415C3630
extern const Matrix_1406F26B0 g_00000001415C3590;   // 0x00000001415C3590
// iblis: differs the identity matrix is copied whole here, the other units read its columns one by one
static const __m128 g_0000000141577E20 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141577E20
static const __m128 g_00000001415780F0 = { 1.0f, 1.0f, 1.0f, 1.0f };   // 0x00000001415780F0


inline __m128 Splat(float f) { return _mm_set1_ps(f); }
inline __m128 Abs(__m128 v)
{
    const __m128i vZero = _mm_setzero_si128();
    return _mm_and_ps(v, _mm_castsi128_ps(_mm_srli_epi32(_mm_cmpeq_epi32(vZero, vZero), 1)));
}
inline __m128 Select(__m128 vMask, __m128 a, __m128 b) { return _mm_or_ps(_mm_and_ps(vMask, a), _mm_andnot_ps(vMask, b)); }
// One over v, or zero where v is about zero.
inline __m128 Invert(const __m128& v)
{
    const __m128 vInverse = _mm_div_ps(_mm_set1_ps(1.0f), v);
    const __m128 vAbs = Abs(v);
    return Select(_mm_cmplt_ps(_mm_set1_ps(1.17549435e-35f), vAbs), vInverse, g_0000000141577E20);
}
inline __m128 Clamp(__m128 v, __m128 vLow, __m128 vHigh) { return _mm_max_ps(vLow, _mm_min_ps(v, vHigh)); }
inline __m128 SetW(__m128 v, __m128 w)
{
    v = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 2, 1, 3));
    v = _mm_move_ss(v, w);
    return _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 2, 1, 3));
}
inline __m128 VectorSet(float x, float y, float z, float w)
{
    __m128 v;
    v.m128_f32[0] = x;
    v.m128_f32[1] = y;
    v.m128_f32[2] = z;
    v.m128_f32[3] = w;
    return v;
}

inline float Abs(float f) { return fabsf(f); }
inline float Max(float a, float b) { return a > b ? a : b; }

// Sets a cloth's collision shape up from its definition: a tapered capsule, or a sphere when one end holds the other.
// 0x0000000140705280
void sub_0000000140705280(Shape_140705280* pShape, const ShapeDef_140705280* pDef, const unsigned short* pBones)
{
    pShape->tFrame0 = g_00000001415C3630;
    pShape->tFrame1 = g_00000001415C3630;
    pShape->tMatrix0 = g_00000001415C3590;
    pShape->tMatrix1 = g_00000001415C3590;
    pShape->tMatrix2 = g_00000001415C3590;
    pShape->tLocal = pDef->tPose;
    const __m128 vScale = SetW(Clamp(pDef->vScale, Splat(0.5f), Splat(2.0f)), g_00000001415780F0);
    pShape->vScale = vScale;
    pShape->vInvScale = Invert(vScale);
    pShape->nType = 0;
    if (pBones && pDef->nBone != -1)
        pShape->nBone = pBones[pDef->nBone];
    else
        pShape->nBone = -1;
    float fRadius0 = pDef->fRadius0;
    float fRadius1 = pDef->fRadius1;
    const float fLength = pDef->fLength;
    float fSine = 0.0f;
    float fCosine = 1.0f;
    if (0.0164041985f >= fRadius0 || 0.0164041985f >= fRadius1 || 0.0f > fLength)
        return;
    if (Abs(fRadius0 - fRadius1) > fLength || 1.17549435e-35f > fLength)
    {
        pShape->nType = 1;
        fRadius0 = fRadius1 = Max(fRadius0, fRadius1);
    }
    else if (0.0164041985f > Abs(fRadius0 - fRadius1))
    {
        pShape->nType = 2;
        fRadius0 = fRadius1 = Max(fRadius0, fRadius1);
    }
    else
    {
        pShape->nType = 3;
        const float fDifference = fRadius1 - fRadius0;
        const float fInvLength = 1.0f / fLength;
        fSine = fDifference * fInvLength;
        fCosine = sqrtf(fLength * fLength - fDifference * fDifference) * fInvLength;
    }
    pShape->vSize = VectorSet(fRadius0, fRadius1, 0.5f * pDef->fLength, pDef->fFriction);
    pShape->vSlope = VectorSet(fSine, fSine / fCosine, 0.0f, 0.0f);
    pShape->nFlags = pDef->nFlags;
}
