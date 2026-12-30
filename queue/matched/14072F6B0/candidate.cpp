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
struct HingeJoint_14072F6B0
{
    char aUnk0x000[0x70];                   // 0x000
    Transform_1406F1550 tMass;              // 0x070
    __m128 vAxis;                           // 0x0B0
    __m128 vInvInertiaAxis0;                // 0x0C0
    __m128 vInvInertiaAxis1;                // 0x0D0
    Transform_1406F1550 tCross0;            // 0x0E0
    Transform_1406F1550 tCross1;            // 0x120
    Transform_1406F1550 tInvInertiaCross0;  // 0x160
    Transform_1406F1550 tInvInertiaCross1;  // 0x1A0
    Transform_1406F1550 tPerp;              // 0x1E0
    Transform_1406F1550 tPerpMass;          // 0x220
    float fAxisMass;                        // 0x260
    char aUnk0x264[0xC];                    // 0x264
    __m128 vPerpImpulse;                    // 0x270
    __m128 vImpulse;                        // 0x280
    float fMotorImpulse;                    // 0x290
    float fLimitImpulse;                    // 0x294
    float fMotorBias;                       // 0x298
    float fMotorSoftness;                   // 0x29C
    char aUnk0x2A0[0x18];                   // 0x2A0
    float fLimitMass;                       // 0x2B8
    unsigned char nLimitState;              // 0x2BC
    char aUnk0x2BD[0x13];                   // 0x2BD
    float fMaxMotorTorque;                  // 0x2D0
};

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
// The dot product by way of the three products, each in all four parts.
inline float DotSum(__m128 a, __m128 b)
{
    const __m128 v = _mm_mul_ps(a, b);
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    return GetX(_mm_add_ps(_mm_add_ps(x, y), z));
}
inline void Add(__m128& p, __m128 v) { p = _mm_add_ps(p, v); }
inline void Subtract(__m128& p, __m128 v) { p = _mm_sub_ps(p, v); }
template<class T> inline T Min(T a, T b) { return a < b ? a : b; }
template<class T> inline T Max(T a, T b) { return a > b ? a : b; }
template<class T> inline const T& Clamp(const T& v, const T& a, const T& b) { return v < a ? a : (v > b ? b : v); }
inline __m128 Rotate(const Transform_1406F1550& t, __m128 v)
{
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 r = _mm_mul_ps(x, t.vX);
    r = _mm_add_ps(r, _mm_mul_ps(y, t.vY));
    return _mm_add_ps(r, _mm_mul_ps(z, t.vZ));
}
inline __m128 InverseRotate(const Transform_1406F1550& t, __m128 v)
{
    const __m128 x = Dot(t.vX, v);
    const __m128 y = Dot(t.vY, v);
    const __m128 z = Dot(t.vZ, v);
    const __m128 xy = _mm_shuffle_ps(x, y, _MM_SHUFFLE(0, 0, 0, 0));
    return _mm_shuffle_ps(xy, z, _MM_SHUFFLE(0, 0, 2, 0));
}

// One round of a hinge: its motor or spring, its limit, the two directions that keep the axes together, and the point.
// 0x000000014072F6B0
void sub_000000014072F6B0(HingeJoint_14072F6B0* pThis, const Step_14072F6B0* pStep, const JointBodies_14072DB50* pBodies)
{
    const int nBody0 = pBodies->nBody0;
    const int nBody1 = pBodies->nBody1;
    __m128 vLinear0 = pStep->pVelocities[nBody0].vLinear;
    __m128 vAngular0 = pStep->pVelocities[nBody0].vAngular;
    __m128 vLinear1 = pStep->pVelocities[nBody1].vLinear;
    __m128 vAngular1 = pStep->pVelocities[nBody1].vAngular;
    const __m128 vInvMass0 = Splat(pBodies->fInvMass0);
    const __m128 vInvMass1 = Splat(pBodies->fInvMass1);
    Transform_1406F1550 tInvInertia0;
    tInvInertia0 = pStep->pInvInertias[nBody0];
    Transform_1406F1550 tInvInertia1;
    tInvInertia1 = pStep->pInvInertias[nBody1];
    {
        const float fSpeed = DotSum(pThis->vAxis, _mm_sub_ps(vAngular1, vAngular0));
        const float fMass = -pThis->fAxisMass;
        float fImpulse = fMass * (fSpeed + pThis->fMotorBias + pThis->fMotorImpulse * pThis->fMotorSoftness);
        const float fMax = GetX(pStep->vStep) * pThis->fMaxMotorTorque;
        const float fNew = Clamp(pThis->fMotorImpulse + fImpulse, -fMax, fMax);
        const float fOld = pThis->fMotorImpulse;
        pThis->fMotorImpulse = fNew;
        fImpulse = fNew - fOld;
        Subtract(vAngular0, _mm_mul_ps(Splat(fImpulse), pThis->vInvInertiaAxis0));
        Add(vAngular1, _mm_mul_ps(Splat(fImpulse), pThis->vInvInertiaAxis1));
    }
    if (pThis->nLimitState > LIMIT_INACTIVE)
    {
        const float fSpeed = DotSum(pThis->vAxis, _mm_sub_ps(vAngular1, vAngular0));
        const float fMass = -pThis->fLimitMass;
        float fImpulse = fMass * fSpeed;
        if (pThis->nLimitState == LIMIT_EQUAL)
        {
            pThis->fLimitImpulse += fImpulse;
        }
        else if (pThis->nLimitState == LIMIT_LOWER)
        {
            const float fNew = Max(pThis->fLimitImpulse + fImpulse, 0.0f);
            fImpulse = fNew - pThis->fLimitImpulse;
            pThis->fLimitImpulse = fNew;
        }
        else if (Hold5(pThis->nLimitState == LIMIT_UPPER))
        {
            const float fNew = Min(pThis->fLimitImpulse + fImpulse, 0.0f);
            fImpulse = fNew - pThis->fLimitImpulse;
            pThis->fLimitImpulse = fNew;
        }
        Subtract(vAngular0, _mm_mul_ps(Splat(fImpulse), pThis->vInvInertiaAxis0));
        Add(vAngular1, _mm_mul_ps(Splat(fImpulse), pThis->vInvInertiaAxis1));
    }
    {
        const __m128 vSpeed = Rotate(pThis->tPerp, _mm_sub_ps(vAngular1, vAngular0));
        const __m128 vImpulse = Rotate(pThis->tPerpMass, Negate(vSpeed));
        Add(pThis->vPerpImpulse, vImpulse);
        const __m128 vTwist = InverseRotate(pThis->tPerp, vImpulse);
        Subtract(vAngular0, Rotate(tInvInertia0, vTwist));
        Add(vAngular1, Rotate(tInvInertia1, vTwist));
    }
    {
        const __m128 vSpin0 = Rotate(pThis->tCross0, vAngular0);
        const __m128 vSpin1 = Rotate(pThis->tCross1, vAngular1);
        const __m128 vSpeed = _mm_sub_ps(_mm_add_ps(_mm_sub_ps(vLinear1, vLinear0), vSpin1), vSpin0);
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
