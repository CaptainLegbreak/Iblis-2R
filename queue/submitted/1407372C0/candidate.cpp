#include <xmmintrin.h>

static const __m128 g_0000000141578980 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141578980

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
struct Step_1407372C0
{
    __m128 vStep;                           // 0x00
    char aUnk0x10[0x38];                    // 0x10
    Velocity_14072DB50* pVelocities;        // 0x48
};
struct SliderJoint_1407372C0
{
    char aUnk0x000[0x50];                   // 0x000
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
};

// Reads an item through references to the array and the index, which keeps the index first in the address.
template<class T, class I> inline T& ItemAt(T* p, I i)
{
    T* const* pp = &p;
    const I* pi = &i;
    return (*pp)[*pi];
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
inline void Add(__m128& p, const __m128& v)
{
    for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: only splits the block here, as the original's operator did
    p = _mm_add_ps(p, v);
}
inline void Subtract(__m128& p, const __m128& v) { p = _mm_sub_ps(p, v); }

// One round of a joint that keeps two points at a distance: an impulse along the axis between them, both ways
// where the shortest and the longest distance are the same, and else one that only pushes and one that only pulls.
// 0x00000001407372C0
void sub_00000001407372C0(SliderJoint_1407372C0* pThis, const Step_1407372C0* pStep, const JointBodies_14072DB50* pBodies)
{
    const int nBody0 = pBodies->nBody0;
    const int nBody1 = pBodies->nBody1;
    const __m128 vInvMass0 = Splat(pBodies->fInvMass0);
    const __m128 vInvMass1 = Splat(pBodies->fInvMass1);
    __m128 vLinear0 = pStep->pVelocities[nBody0].vLinear;
    __m128 vAngular0 = pStep->pVelocities[nBody0].vAngular;
    __m128 vLinear1 = pStep->pVelocities[nBody1].vLinear;
    __m128 vAngular1 = pStep->pVelocities[nBody1].vAngular;
    if (pThis->fMin == pThis->fMax && pThis->fMin > 0.0f)
    {
        const __m128 vSpin0 = Dot(pThis->vCross0, vAngular0);
        const __m128 vSpin1 = Dot(pThis->vCross1, vAngular1);
        const __m128 vSpeed = _mm_sub_ps(_mm_add_ps(Dot(_mm_sub_ps(vLinear1, vLinear0), pThis->vAxis), vSpin1), vSpin0);
        const __m128 vImpulse = _mm_mul_ps(Negate(pThis->vMass), _mm_add_ps(_mm_add_ps(vSpeed, pThis->vMinBias), _mm_mul_ps(pThis->vSoftness, pThis->vMinImpulse)));
        Add(pThis->vMinImpulse, vImpulse);
        const __m128 vPush = _mm_mul_ps(vImpulse, pThis->vAxis);
        Subtract(vLinear0, _mm_mul_ps(vInvMass0, vPush));
        Subtract(vAngular0, _mm_mul_ps(vImpulse, pThis->vInvInertiaCross0));
        Add(vLinear1, _mm_mul_ps(vInvMass1, vPush));
        Add(vAngular1, _mm_mul_ps(vImpulse, pThis->vInvInertiaCross1));
    }
    else
    {
        if (pThis->fMin > 0.0f)
        {
            const __m128 vSpin0 = Dot(pThis->vCross0, vAngular0);
            const __m128 vSpin1 = Dot(pThis->vCross1, vAngular1);
            const __m128 vSpeed = _mm_sub_ps(_mm_add_ps(Dot(_mm_sub_ps(vLinear1, vLinear0), pThis->vAxis), vSpin1), vSpin0);
            __m128 vImpulse = _mm_mul_ps(Negate(pThis->vMass), _mm_add_ps(_mm_add_ps(vSpeed, pThis->vMinBias), _mm_mul_ps(pThis->vSoftness, pThis->vMinImpulse)));
            const __m128 vOld = pThis->vMinImpulse;
            pThis->vMinImpulse = _mm_max_ps(g_0000000141578980, _mm_add_ps(pThis->vMinImpulse, vImpulse));
            vImpulse = _mm_sub_ps(pThis->vMinImpulse, vOld);
            const __m128 vPush = _mm_mul_ps(vImpulse, pThis->vAxis);
            Subtract(vLinear0, _mm_mul_ps(vInvMass0, vPush));
            Subtract(vAngular0, _mm_mul_ps(vImpulse, pThis->vInvInertiaCross0));
            Add(vLinear1, _mm_mul_ps(vInvMass1, vPush));
            Add(vAngular1, _mm_mul_ps(vImpulse, pThis->vInvInertiaCross1));
        }
        if (pThis->fMax > 0.0f)
        {
            const __m128 vAxis = Negate(pThis->vAxis);
            const __m128 vSpin0 = Dot(pThis->vCross0, vAngular0);
            const __m128 vSpin1 = Dot(pThis->vCross1, vAngular1);
            const __m128 vSpeed = _mm_add_ps(_mm_sub_ps(Dot(_mm_sub_ps(vLinear1, vLinear0), vAxis), vSpin1), vSpin0);
            __m128 vImpulse = _mm_mul_ps(Negate(pThis->vMass), _mm_add_ps(_mm_add_ps(vSpeed, pThis->vMaxBias), _mm_mul_ps(pThis->vSoftness, pThis->vMaxImpulse)));
            const __m128 vOld = pThis->vMaxImpulse;
            pThis->vMaxImpulse = _mm_max_ps(g_0000000141578980, _mm_add_ps(pThis->vMaxImpulse, vImpulse));
            vImpulse = _mm_sub_ps(pThis->vMaxImpulse, vOld);
            const __m128 vPush = _mm_mul_ps(vImpulse, vAxis);
            Subtract(vLinear0, _mm_mul_ps(vInvMass0, vPush));
            Add(vAngular0, _mm_mul_ps(vImpulse, pThis->vInvInertiaCross0));
            Add(vLinear1, _mm_mul_ps(vInvMass1, vPush));
            Subtract(vAngular1, _mm_mul_ps(vImpulse, pThis->vInvInertiaCross1));
        }
    }
    pStep->pVelocities[nBody0].vLinear = vLinear0;
    ItemAt(pStep->pVelocities, nBody0).vAngular = vAngular0;
    pStep->pVelocities[nBody1].vLinear = vLinear1;
    pStep->pVelocities[nBody1].vAngular = vAngular1;
}
