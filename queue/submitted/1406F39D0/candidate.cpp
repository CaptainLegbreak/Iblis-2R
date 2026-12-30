#include <emmintrin.h>

struct Pose_1406F1710
{
    __m128 vPosition;                       // 0x00
    __m128 vRotation;                       // 0x10
};
struct Body_1406F1550
{
    int nIndex;                             // 0x000
    char aUnk0x004[0xC];                    // 0x004
    Pose_1406F1710 tPose;                   // 0x010
    __m128 vLinear;                         // 0x030
    __m128 vAngular;                        // 0x040
    __m128 vCenter;                         // 0x050
    __m128 vCenterRotation;                 // 0x060
    __m128 vLocalCenter;                    // 0x070
    __m128 vCenter0;                        // 0x080
    __m128 vRotation0;                      // 0x090
    char aUnk0x0A0[0x120];                  // 0x0A0
};
struct Static_1406F39D0
{
    __m128 vRotation;                       // 0x00
    __m128 vPosition;                       // 0x10
    char aUnk0x20[0x30];                    // 0x20
};
struct Fixture_1406F1550
{
    char aUnk0x00[0x38];                    // 0x00
    int nBody;                              // 0x38
    char aUnk0x3C[0x5C];                    // 0x3C
    char n98;                               // 0x98
};
struct World_1406F1550
{
    char aUnk0x000[0x501];                  // 0x000
    bool bInStep;                           // 0x501
    bool b502;                              // 0x502
    char aUnk0x503[0xF5];                   // 0x503
    Body_1406F1550* pBodies;                // 0x5F8
    char aUnk0x600[0x10];                   // 0x600
    Static_1406F39D0* pStatics;             // 0x610
};
static const __m128 g_0000000141577EA0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141577EA0

inline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
inline __m128 Cross(__m128 a, __m128 b)
{
    const __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 c = _mm_sub_ps(_mm_mul_ps(a, b1), _mm_mul_ps(a1, b));
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}
inline __m128 Rotate(__m128 vRotation, __m128 v)
{
    const __m128 w = _mm_shuffle_ps(vRotation, vRotation, _MM_SHUFFLE(3, 3, 3, 3));
    const __m128 t = _mm_add_ps(Cross(vRotation, v), _mm_mul_ps(w, v));
    const __m128 c = Cross(vRotation, t);
    return _mm_add_ps(_mm_add_ps(c, c), v);
}
inline __m128 Dot4(__m128 a, __m128 b)
{
    __m128 t = _mm_mul_ps(a, b);
    t = _mm_add_ps(t, _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 3, 0, 1)));
    return _mm_add_ps(_mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 0, 3, 2)), t);
}
inline __m128 Normalize4(__m128 v)
{
    const float fLength = _mm_cvtss_f32(_mm_sqrt_ss(Dot4(v, v)));
    return _mm_mul_ps(_mm_set1_ps(1.0f / fLength), v);
}
inline __m128 Lerp(__m128 a, __m128 b, __m128 t) { return _mm_add_ps(_mm_mul_ps(_mm_sub_ps(b, a), t), a); }
// Blends two rotations the short way round.
inline __m128 LerpRotation(__m128 a, __m128 b, __m128 t)
{
    const __m128 vSame = _mm_cmplt_ps(g_0000000141577EA0, Dot4(b, a));
    const __m128 vNear = _mm_or_ps(_mm_andnot_ps(vSame, Negate(b)), _mm_and_ps(vSame, b));
    return Normalize4(Lerp(a, vNear, t));
}
inline void GetPoseAt(const Body_1406F1550* pBody, Pose_1406F1710* pPose, __m128 vTime)
{
    const __m128 vRotation = LerpRotation(pBody->vRotation0, pBody->vCenterRotation, vTime);
    const __m128 vOffset = Rotate(vRotation, pBody->vLocalCenter);
    pPose->vRotation = vRotation;
    pPose->vPosition = _mm_sub_ps(Lerp(pBody->vCenter0, pBody->vCenter, vTime), vOffset);
}

// Gives where a fixture's body is, at the start of the step when one is under way.
// 0x00000001406F39D0
Pose_1406F1710* sub_00000001406F39D0(const Fixture_1406F1550* pFixture, Pose_1406F1710* pPose, const World_1406F1550* pWorld)
{
    Pose_1406F1710 tPose;
    if (pFixture->n98 == 1)
    {
        const Body_1406F1550* const pBody = &pWorld->pBodies[pFixture->nBody];
        if (pWorld->bInStep && !pWorld->b502)
        {
            GetPoseAt(pBody, pPose, g_0000000141577EA0);
            return pPose;
        }
        tPose.vRotation = pBody->tPose.vRotation;
        tPose.vPosition = pBody->tPose.vPosition;
    }
    else
    {
        const Static_1406F39D0* const pStatic = &pWorld->pStatics[pFixture->nBody];
        tPose.vRotation = pStatic->vRotation;
        tPose.vPosition = pStatic->vPosition;
    }
    *pPose = tPose;
    return pPose;
}
