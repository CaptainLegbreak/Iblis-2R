#include <emmintrin.h>

struct Transform_1406F1550
{
    __m128 vX;                              // 0x00
    __m128 vY;                              // 0x10
    __m128 vZ;                              // 0x20
    __m128 vPosition;                       // 0x30
};
struct JointBodies_14072DB50
{
    char aUnk0x00[0x90];                    // 0x00
    float fInvMass0;                        // 0x90
    float fInvMass1;                        // 0x94
    char aUnk0x98[0x30];                    // 0x98
    int nBody0;                             // 0xC8
    int nBody1;                             // 0xCC
};
struct Velocity_14072DB50
{
    __m128 vLinear;                         // 0x00
    __m128 vAngular;                        // 0x10
};
struct Pose_1406F1710
{
    __m128 vPosition;                       // 0x00
    __m128 vRotation;                       // 0x10
};
struct Step_140736D40
{
    __m128 vStep;                           // 0x00
    __m128 vInvStep;                        // 0x10
    __m128 vStepRatio;                      // 0x20
    char aUnk0x30[8];                       // 0x30
    bool bWarmStart;                        // 0x38
    Pose_1406F1710* pPoses;                 // 0x40
    Velocity_14072DB50* pVelocities;        // 0x48
    Transform_1406F1550* pInvInertias;      // 0x50
};
struct Body_140736D40
{
    char aUnk0x000[0x50];                   // 0x000
    __m128 vCenter;                         // 0x050
    char aUnk0x060[0x10];                   // 0x060
    __m128 vLocalCenter;                    // 0x070
};
struct DistanceJoint_140736D40
{
    char aUnk0x000[0x10];                   // 0x000
    __m128 vLocalPoint0;                    // 0x010
    __m128 vLocalPoint1;                    // 0x020
    __m128 vLocalCenter0;                   // 0x030
    __m128 vLocalCenter1;                   // 0x040
    __m128 vAxis;                           // 0x050
    __m128 vCross0;                         // 0x060
    __m128 vCross1;                         // 0x070
    __m128 vInvInertiaCross0;               // 0x080
    __m128 vInvInertiaCross1;               // 0x090
    __m128 vMinImpulse;                     // 0x0A0
    __m128 vMaxImpulse;                     // 0x0B0
    __m128 vMass;                           // 0x0C0
    __m128 vSoftness;                       // 0x0D0
    __m128 vMinBias;                        // 0x0E0
    __m128 vMaxBias;                        // 0x0F0
    float fMin;                             // 0x100
    float fMax;                             // 0x104
    float fFrequency;                       // 0x108
    float fDamping;                         // 0x10C
};
static const __m128 g_0000000141577E20 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141577E20
extern const float g_0000000141735940;   // 0x0000000141735940
static const __m128 g_0000000141578980 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141578980
static const __m128 g_0000000141578960 = _mm_castsi128_ps(_mm_set1_epi32(0x3C866219));   // 0x0000000141578960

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
    __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    a1 = _mm_mul_ps(a1, b);
    b1 = _mm_mul_ps(a, b1);
    __m128 c = _mm_sub_ps(b1, a1);
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}
inline __m128 Rotate(__m128 q, __m128 v)
{
    __m128 t = _mm_add_ps(Cross(q, v), _mm_mul_ps(_mm_shuffle_ps(q, q, _MM_SHUFFLE(3, 3, 3, 3)), v));
    t = Cross(q, t);
    return _mm_add_ps(v, _mm_add_ps(t, t));
}
inline __m128 Abs(__m128 v)
{
    const __m128i vZero = _mm_setzero_si128();
    return _mm_and_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_cmpeq_epi32(vZero, vZero), 1)), v);
}
inline __m128 Select(__m128 vMask, __m128 a, __m128 b) { return _mm_or_ps(_mm_and_ps(vMask, a), _mm_andnot_ps(vMask, b)); }
// One over v, or zero where v is about zero.
inline __m128 Invert(const __m128& v)
{
    const __m128 vInverse = _mm_div_ps(_mm_set1_ps(1.0f), v);
    const __m128 vAbs = Abs(v);
    return Select(_mm_cmplt_ps(_mm_set1_ps(1.17549435e-35f), vAbs), vInverse, g_0000000141577E20);
}
inline __m128 Rotate(const Transform_1406F1550& t, __m128 v)
{
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 r = _mm_mul_ps(x, t.vX);
    r = _mm_add_ps(r, _mm_mul_ps(y, t.vY));
    return _mm_add_ps(r, _mm_mul_ps(z, t.vZ));
}
inline __m128 Normalize(__m128 v)
{
    __m128 t = DotScalar(v, v);
    t = _mm_div_ss(_mm_load_ss(&g_0000000141735940), _mm_sqrt_ss(t));
    return _mm_mul_ps(_mm_shuffle_ps(t, t, 0), v);
}
inline void Add(__m128& p, const __m128& v) { p = _mm_add_ps(p, v); }
inline void Subtract(__m128& p, const __m128& v) { p = _mm_sub_ps(p, v); }
inline __m128 LengthV(__m128 v) { return SplatX(_mm_sqrt_ss(DotScalar(v, v))); }
inline void Scale(__m128& p, const __m128& v) { p = _mm_mul_ps(p, v); }
inline bool IsLess(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmplt_ps(a, b)) == 15; }
inline __m128 Reciprocal(__m128 v) { return _mm_div_ps(_mm_set1_ps(1.0f), v); }

// Gets a joint that keeps two points at a distance ready for a step: the axis, the masses along it, the spring's
// softness and bias, and the impulse of the last step to start from.
// 0x0000000140736D40
void sub_0000000140736D40(DistanceJoint_140736D40* pThis, const Body_140736D40* pBody0, const Body_140736D40* pBody1, const JointBodies_14072DB50* pBodies, const Step_140736D40* pStep)
{
    const int nBody0 = pBodies->nBody0;
    const int nBody1 = pBodies->nBody1;
    pThis->vLocalCenter0 = pBody0->vLocalCenter;
    pThis->vLocalCenter1 = pBody1->vLocalCenter;
    const __m128 vInvMass0 = Splat(pBodies->fInvMass0);
    const __m128 vInvMass1 = Splat(pBodies->fInvMass1);
    const Transform_1406F1550 tInvInertia0 = pStep->pInvInertias[nBody0];
    const Transform_1406F1550 tInvInertia1 = pStep->pInvInertias[nBody1];
    const __m128 vRotation0 = pStep->pPoses[nBody0].vRotation;
    const __m128 vRotation1 = pStep->pPoses[nBody1].vRotation;
    const __m128 vCenter0 = pBody0->vCenter;
    const __m128 vCenter1 = pBody1->vCenter;
    const __m128 vArm0 = Rotate(vRotation0, _mm_sub_ps(pThis->vLocalPoint0, pThis->vLocalCenter0));
    const __m128 vArm1 = Rotate(vRotation1, _mm_sub_ps(pThis->vLocalPoint1, pThis->vLocalCenter1));
    const __m128 vOut = _mm_add_ps(_mm_sub_ps(vCenter1, vCenter0), _mm_sub_ps(vArm1, vArm0));
    __m128 vInvMass;
    if (IsLess(_mm_mul_ps(g_0000000141578960, g_0000000141578960), Dot(vOut, vOut)))
    {
        pThis->vAxis = Normalize(vOut);
        pThis->vCross0 = Cross(vArm0, pThis->vAxis);
        pThis->vCross1 = Cross(vArm1, pThis->vAxis);
        pThis->vInvInertiaCross0 = Rotate(tInvInertia0, pThis->vCross0);
        pThis->vInvInertiaCross1 = Rotate(tInvInertia1, pThis->vCross1);
        const __m128 vMass1 = Dot(pThis->vCross1, pThis->vInvInertiaCross1);
        const __m128 vMass0 = Dot(pThis->vCross0, pThis->vInvInertiaCross0);
        vInvMass = _mm_add_ps(_mm_add_ps(_mm_add_ps(vInvMass0, vInvMass1), vMass0), vMass1);
        pThis->vMass = Invert(vInvMass);
    }
    else
    {
        pThis->vAxis = g_0000000141578980;
        pThis->vCross0 = g_0000000141578980;
        pThis->vCross1 = g_0000000141578980;
        pThis->vInvInertiaCross0 = g_0000000141578980;
        pThis->vInvInertiaCross1 = g_0000000141578980;
        pThis->vMinImpulse = g_0000000141578980;
        pThis->vMaxImpulse = g_0000000141578980;
        vInvMass = g_0000000141578980;
        pThis->vMass = g_0000000141578980;
    }
    const __m128 vLength = LengthV(vOut);
    const __m128 vMinError = _mm_sub_ps(vLength, Splat(pThis->fMin));
    const __m128 vMaxError = _mm_sub_ps(Splat(pThis->fMax), vLength);
    if (pThis->fFrequency > 0.0f)
    {
        const __m128 h = pStep->vStep;
        const __m128 vOmega = Splat(6.28318548f * pThis->fFrequency);
        const __m128 vMass = pThis->vMass;
        const __m128 vDamping = _mm_mul_ps(_mm_mul_ps(Splat(2.0f * pThis->fDamping), vOmega), vMass);
        const __m128 vStiffness = _mm_mul_ps(_mm_mul_ps(vOmega, vOmega), vMass);
        pThis->vSoftness = Invert(_mm_mul_ps(h, _mm_add_ps(vDamping, _mm_mul_ps(h, vStiffness))));
        const __m128 vScale = _mm_mul_ps(_mm_mul_ps(h, pThis->vSoftness), vStiffness);
        pThis->vMinBias = _mm_mul_ps(vScale, vMinError);
        pThis->vMaxBias = _mm_mul_ps(vScale, vMaxError);
        pThis->vMass = Reciprocal(_mm_add_ps(vInvMass, pThis->vSoftness));
    }
    else
    {
        pThis->vSoftness = g_0000000141578980;
        pThis->vMinBias = _mm_mul_ps(_mm_max_ps(g_0000000141578980, vMinError), pStep->vInvStep);
        pThis->vMaxBias = _mm_mul_ps(_mm_max_ps(g_0000000141578980, vMaxError), pStep->vInvStep);
    }
    if (pStep->bWarmStart)
    {
        const __m128 vRatio = pStep->vStepRatio;
        Scale(pThis->vMinImpulse, vRatio);
        Scale(pThis->vMaxImpulse, vRatio);
        const __m128 vImpulse = _mm_sub_ps(pThis->vMinImpulse, pThis->vMaxImpulse);
        const __m128 vPush = _mm_mul_ps(vImpulse, pThis->vAxis);
        Subtract(pStep->pVelocities[nBody0].vLinear, _mm_mul_ps(vInvMass0, vPush));
        Subtract(pStep->pVelocities[nBody0].vAngular, _mm_mul_ps(vImpulse, pThis->vInvInertiaCross0));
        Add(pStep->pVelocities[nBody1].vLinear, _mm_mul_ps(vInvMass1, vPush));
        Add(pStep->pVelocities[nBody1].vAngular, _mm_mul_ps(vImpulse, pThis->vInvInertiaCross1));
        return;
    }
    pThis->vMinImpulse = g_0000000141578980;
    pThis->vMaxImpulse = g_0000000141578980;
}
