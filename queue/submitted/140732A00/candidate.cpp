// iblis: std:c++17
#include <xmmintrin.h>

template<class T> __forceinline T Hold1(T v) { T r = v; T& q = r; return q; }
template<class T> __forceinline T Hold2(const T& v) { T r = v; const T& q = r; return q; }
template<class T> struct HoldS { T v; };
template<class T> __forceinline T Hold3(T v) { HoldS<T> s; s.v = v; const HoldS<T>& r = s; return r.v; }
template<class T> __forceinline bool Hold4(T v) { bool b = !!v; bool& q = b; return q; }
template<class T> __forceinline int Hold5(T v) { int n = (int)v; int& q = n; return q; }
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
struct Transform_1406F1550
{
    __m128 vX;                              // 0x00
    __m128 vY;                              // 0x10
    __m128 vZ;                              // 0x20
    __m128 vPosition;                       // 0x30
};
struct Step_14072F6B0
{
    __m128 vStep;                           // 0x00
    char aUnk0x10[0x38];                    // 0x10
    Velocity_14072DB50* pVelocities;        // 0x48
    Transform_1406F1550* pInvInertias;      // 0x50
};
enum LimitState_14072F6B0
{
    LIMIT_NONE,
    LIMIT_INACTIVE,
    LIMIT_LOWER,
    LIMIT_UPPER,
    LIMIT_EQUAL
};
struct BallJoint_140732A00
{
    char aUnk0x000[0x70];                   // 0x000
    __m128 vImpulse;                        // 0x070
    __m128 vMotorImpulse;                   // 0x080
    float fConeImpulse;                     // 0x090
    float fTwistImpulse;                    // 0x094
    char aUnk0x098[8];                      // 0x098
    Transform_1406F1550 tCross0;            // 0x0A0
    Transform_1406F1550 tCross1;            // 0x0E0
    Transform_1406F1550 tInvInertiaCross0;  // 0x120
    Transform_1406F1550 tInvInertiaCross1;  // 0x160
    __m128 vConeAxis;                       // 0x1A0
    __m128 vInvInertiaCone0;                // 0x1B0
    __m128 vInvInertiaCone1;                // 0x1C0
    __m128 vTwistAxis;                      // 0x1D0
    __m128 vInvInertiaTwist0;               // 0x1E0
    __m128 vInvInertiaTwist1;               // 0x1F0
    Transform_1406F1550 tMass;              // 0x200
    Transform_1406F1550 tMotorMass;         // 0x240
    float fConeMass;                        // 0x280
    float fTwistMass;                       // 0x284
    char aUnk0x288[0x28];                   // 0x288
    __m128 vMotorBias;                      // 0x2B0
    __m128 vMotorSoftness;                  // 0x2C0
    char aUnk0x2D0[0x2D];                   // 0x2D0
    unsigned char nConeState;               // 0x2FD
    unsigned char nTwistState;              // 0x2FE
    __m128 vMaxMotorTorque;                 // 0x300
};
static const __m128 g_0000000141577EB0 = { 0.5f, 0.5f, 0.5f, 0.5f };   // 0x0000000141577EB0
static const __m128 g_0000000141578840 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141578840

inline float GetX(__m128 v)
{
    float f;
    _mm_store_ss(&f, v);
    return f;
}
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
inline void Add(__m128& p, __m128 v) { p = _mm_add_ps(p, v); }
inline void Subtract(__m128& p, __m128 v) { p = _mm_sub_ps(p, v); }
inline bool IsLess(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmplt_ps(a, b)) == 15; }
// Makes v about one long; vSquare is the square of its length.
inline __m128 NormalizeEstimate(__m128 v, __m128 vSquare)
{
    const __m128 r = _mm_rsqrt_ps(vSquare);
    const __m128 e = _mm_sub_ps(g_0000000141577EB0, _mm_mul_ps(_mm_mul_ps(g_0000000141577EB0, vSquare), _mm_mul_ps(r, r)));
    return _mm_mul_ps(v, _mm_add_ps(_mm_mul_ps(e, r), r));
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

// One round of a ball joint: its motor or spring, the limit of its cone, the limit of its twist, and the point.
// 0x0000000140732A00
void sub_0000000140732A00(BallJoint_140732A00* pThis, const Step_14072F6B0* pStep, const JointBodies_14072DB50* pBodies)
{
    const int nBody0 = pBodies->nBody0;
    const int nBody1 = pBodies->nBody1;
    __m128 vLinear0 = pStep->pVelocities[nBody0].vLinear;
    __m128 vAngular0 = pStep->pVelocities[nBody0].vAngular;
    __m128 vLinear1 = pStep->pVelocities[nBody1].vLinear;
    __m128 vAngular1 = pStep->pVelocities[nBody1].vAngular;
    const __m128 vInvMass0 = Splat(pBodies->fInvMass0);
    const __m128 vInvMass1 = Splat(pBodies->fInvMass1);
    const Transform_1406F1550 tInvInertia0 = pStep->pInvInertias[nBody0];
    const Transform_1406F1550 tInvInertia1 = pStep->pInvInertias[nBody1];
    {
        const __m128 vSpin = _mm_sub_ps(vAngular1, vAngular0);
        const __m128 vError = _mm_add_ps(_mm_add_ps(vSpin, pThis->vMotorBias), _mm_mul_ps(pThis->vMotorSoftness, pThis->vMotorImpulse));
        __m128 vImpulse = Negate(Rotate(pThis->tMotorMass, vError));
        __m128 vNew = _mm_add_ps(pThis->vMotorImpulse, vImpulse);
        const __m128 vMax = _mm_mul_ps(pStep->vStep, pThis->vMaxMotorTorque);
        const __m128 vSquare = Dot(vNew, vNew);
        if (IsLess(_mm_mul_ps(vMax, vMax), vSquare))
            vNew = _mm_mul_ps(vMax, NormalizeEstimate(vNew, vSquare));
        vImpulse = _mm_sub_ps(vNew, pThis->vMotorImpulse);
        pThis->vMotorImpulse = vNew;
        Subtract(vAngular0, Rotate(tInvInertia0, vImpulse));
        Add(vAngular1, Rotate(tInvInertia1, vImpulse));
    }
    if (pThis->nConeState > LIMIT_INACTIVE)
    {
        const __m128 vSpeed = Dot(pThis->vConeAxis, _mm_sub_ps(vAngular1, vAngular0));
        __m128 vImpulse = _mm_mul_ps(Negate(Splat(pThis->fConeMass)), vSpeed);
        if (pThis->nConeState == LIMIT_EQUAL)
        {
            const float fImpulse = GetX(vImpulse);
            pThis->fConeImpulse += fImpulse;
        }
        else if (pThis->nConeState == LIMIT_LOWER)
        {
            const __m128 vNew = _mm_max_ps(_mm_add_ps(Splat(pThis->fConeImpulse), vImpulse), g_0000000141578840);
            vImpulse = _mm_sub_ps(vNew, Splat(pThis->fConeImpulse));
            pThis->fConeImpulse = GetX(vNew);
        }
        else if (pThis->nConeState == LIMIT_UPPER)
        {
            const __m128 vNew = _mm_min_ps(_mm_add_ps(Splat(pThis->fConeImpulse), vImpulse), g_0000000141578840);
            vImpulse = _mm_sub_ps(vNew, Splat(pThis->fConeImpulse));
            pThis->fConeImpulse = GetX(vNew);
        }
        Subtract(vAngular0, _mm_mul_ps(vImpulse, pThis->vInvInertiaCone0));
        Add(vAngular1, _mm_mul_ps(vImpulse, pThis->vInvInertiaCone1));
    }
    if (pThis->nTwistState == LIMIT_UPPER)
    {
        const __m128 vSpeed = Dot(pThis->vTwistAxis, _mm_sub_ps(vAngular1, vAngular0));
        __m128 vImpulse = _mm_mul_ps(Negate(Splat(pThis->fTwistMass)), vSpeed);
        const __m128 vNew = _mm_min_ps(_mm_add_ps(Splat(pThis->fTwistImpulse), vImpulse), g_0000000141578840);
        vImpulse = _mm_sub_ps(vNew, Splat(pThis->fTwistImpulse));
        pThis->fTwistImpulse = GetX(vNew);
        Subtract(vAngular0, _mm_mul_ps(vImpulse, pThis->vInvInertiaTwist0));
        Add(vAngular1, _mm_mul_ps(vImpulse, pThis->vInvInertiaTwist1));
    }
    {
        const __m128 vSpin0 = Rotate(pThis->tCross0, vAngular0);
        const __m128 vSpin1 = Rotate(pThis->tCross1, vAngular1);
        const __m128 vOut = _mm_sub_ps(vLinear1, vLinear0);
        const __m128 vSpeed = _mm_sub_ps(_mm_add_ps(vOut, vSpin1), vSpin0);
        const __m128 vImpulse = Rotate(pThis->tMass, Negate(vSpeed));
        Add(pThis->vImpulse, vImpulse);
        Subtract(vLinear0, _mm_mul_ps(vInvMass0, vImpulse));
        Subtract(vAngular0, Rotate(pThis->tInvInertiaCross0, vImpulse));
        Add(vLinear1, _mm_mul_ps(vInvMass1, vImpulse));
        Add(vAngular1, Rotate(pThis->tInvInertiaCross1, vImpulse));
    }
    pStep->pVelocities[nBody0].vLinear = vLinear0;
    pStep->pVelocities[nBody0].vAngular = vAngular0;
    pStep->pVelocities[nBody1].vLinear = vLinear1;
    pStep->pVelocities[nBody1].vAngular = vAngular1;
}
