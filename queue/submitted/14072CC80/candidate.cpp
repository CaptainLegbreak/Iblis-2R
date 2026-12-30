#include <xmmintrin.h>

extern const float g_0000000141735578;     // 0x0000000141735578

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
struct Step_14072CC80
{
    __m128 vStep;                           // 0x00
    char aUnk0x10[0x38];                    // 0x10
    Velocity_14072DB50* pVelocities;        // 0x48
    Transform_1406F1550* pInvInertias;      // 0x50
};
struct Joint_14072CC80
{
    char aUnk0x000[0x50];                   // 0x000
    Transform_1406F1550 tMass;              // 0x050
    __m128 vImpulse;                        // 0x090
    Transform_1406F1550 tCross0;            // 0x0A0
    Transform_1406F1550 tCross1;            // 0x0E0
    Transform_1406F1550 tAngularMass;       // 0x120
    __m128 vAngularImpulse;                 // 0x160
    float fMaxTorque;                       // 0x170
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
inline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
inline void Add(__m128& p, const __m128& v) { p = _mm_add_ps(p, v); }
inline void Subtract(__m128& p, const __m128& v) { p = _mm_sub_ps(p, v); }
inline __m128 Rotate(const Transform_1406F1550& t, __m128 v)
{
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 r = _mm_mul_ps(x, t.vX);
    r = _mm_add_ps(r, _mm_mul_ps(y, t.vY));
    return _mm_add_ps(r, _mm_mul_ps(t.vZ, z));
}
inline __m128 InverseRotate(const Transform_1406F1550& t, __m128 v)
{
    const __m128 x = Dot(t.vX, v);
    const __m128 y = Dot(t.vY, v);
    const __m128 z = Dot(t.vZ, v);
    const __m128 xy = _mm_shuffle_ps(x, y, _MM_SHUFFLE(0, 0, 0, 0));
    return _mm_shuffle_ps(xy, z, _MM_SHUFFLE(0, 0, 2, 0));
}
inline bool IsGreater(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmplt_ps(b, a)) == 15; }
inline bool IsNotZero(__m128 v) { return _mm_cvtss_f32(Dot(v, v)) > g_0000000141735578; }
inline __m128 Normalize(__m128 v)
{
    const float fLength = _mm_cvtss_f32(_mm_sqrt_ss(DotScalar(v, v)));
    return _mm_mul_ps(_mm_set1_ps(1.0f / fLength), v);
}

// One round of a joint that holds two bodies together: an impulse against the speed between their points, and,
// where the joint has a torque, one against the difference of their spins, kept within that torque.
// 0x000000014072CC80
void sub_000000014072CC80(Joint_14072CC80* pThis, const Step_14072CC80* pStep, const JointBodies_14072DB50* pBodies)
{
    const int nBody0 = pBodies->nBody0;
    const int nBody1 = pBodies->nBody1;
    __m128 vLinear0 = pStep->pVelocities[nBody0].vLinear;
    __m128 vAngular0 = pStep->pVelocities[nBody0].vAngular;
    __m128 vLinear1 = pStep->pVelocities[nBody1].vLinear;
    __m128 vAngular1 = pStep->pVelocities[nBody1].vAngular;
    const Transform_1406F1550 tInvInertia0 = pStep->pInvInertias[nBody0];
    const Transform_1406F1550 tInvInertia1 = pStep->pInvInertias[nBody1];
    {
        const __m128 vSpin0 = Rotate(pThis->tCross0, vAngular0);
        const __m128 vSpeed = _mm_sub_ps(_mm_sub_ps(_mm_add_ps(vLinear1, Rotate(pThis->tCross1, vAngular1)), vLinear0), vSpin0);
        const __m128 vImpulse = Rotate(pThis->tMass, Negate(vSpeed));
        Subtract(vLinear0, _mm_mul_ps(Splat(pBodies->fInvMass0), vImpulse));
        Subtract(vAngular0, Rotate(tInvInertia0, InverseRotate(pThis->tCross0, vImpulse)));
        Add(vLinear1, _mm_mul_ps(Splat(pBodies->fInvMass1), vImpulse));
        Add(vAngular1, Rotate(tInvInertia1, InverseRotate(pThis->tCross1, vImpulse)));
        Add(pThis->vImpulse, vImpulse);
    }
    if (pThis->fMaxTorque > 0.0f)
    {
        __m128 vImpulse = Rotate(pThis->tAngularMass, Negate(_mm_sub_ps(vAngular1, vAngular0)));
        __m128 vTotal = _mm_add_ps(pThis->vAngularImpulse, vImpulse);
        const __m128 vMax = _mm_mul_ps(pStep->vStep, Splat(pThis->fMaxTorque));
        if (IsGreater(Dot(vTotal, vTotal), _mm_mul_ps(vMax, vMax)))
        {
            if (IsNotZero(vTotal))
                vTotal = _mm_mul_ps(Normalize(vTotal), vMax);
        }
        vImpulse = _mm_sub_ps(vTotal, pThis->vAngularImpulse);
        pThis->vAngularImpulse = vTotal;
        vAngular0 = _mm_sub_ps(vAngular0, Rotate(tInvInertia0, vImpulse));
        Add(vAngular1, Rotate(tInvInertia1, vImpulse));
    }
    pStep->pVelocities[nBody0].vLinear = vLinear0;
    pStep->pVelocities[nBody0].vAngular = vAngular0;
    pStep->pVelocities[nBody1].vLinear = vLinear1;
    pStep->pVelocities[nBody1].vAngular = vAngular1;
}
