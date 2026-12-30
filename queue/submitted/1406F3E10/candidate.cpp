#include <emmintrin.h>

struct Transform_1406F1550
{
    __m128 vX;                              // 0x00
    __m128 vY;                              // 0x10
    __m128 vZ;                              // 0x20
    __m128 vPosition;                       // 0x30
};
struct Bounds_1406F3B50
{
    __m128 vMin;                            // 0x00
    __m128 vMax;                            // 0x10

    Bounds_1406F3B50() {}
    Bounds_1406F3B50(__m128 a, __m128 b) : vMin(a), vMax(b) {}
};
struct Sphere_1406F3B50
{
    __m128 vCenter;                         // 0x00
    float fRadius;                          // 0x10
};
struct Capsule_1406F3B50
{
    __m128 vStart;                          // 0x00
    __m128 vEnd;                            // 0x10
    float fRadius;                          // 0x20
};
struct Hull_1406F3B50
{
    char aUnk0x00[0x10];                    // 0x00
    __m128* pPoints;                        // 0x10
    char aUnk0x18[0x18];                    // 0x18
    int nPoints;                            // 0x30
    char aUnk0x34[0x1C];                    // 0x34
};
namespace
{
struct MeshData_140710AE0
{
    float aMin[3];                          // 0x00
    float aMax[3];                          // 0x0C
};
struct Mesh_1406F3B50
{
    __m128 vScale;                          // 0x00
    char aUnk0x10[0x10];                    // 0x10
    const MeshData_140710AE0* pData;        // 0x20
    char aUnk0x28[0x28];                    // 0x28

    Bounds_1406F3B50 sub_0000000140710AE0() const;   // 0x0000000140710AE0
};
static const __m128 g_00000001415781A0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415781A0

inline __m128 VectorSet(float x, float y, float z)
{
    __m128 v;
    v.m128_f32[0] = x;
    v.m128_f32[1] = y;
    v.m128_f32[2] = z;
    v.m128_f32[3] = 0.0f;
    return v;
}
inline __m128 VectorSet(const float* p) { return VectorSet(p[0], p[1], p[2]); }

inline __m128* Scale(__m128* p, const __m128* v) { *p = _mm_mul_ps(*p, *v); return p; }

// The bounds of a mesh at its scale.
// 0x0000000140710AE0
__declspec(noinline) Bounds_1406F3B50 Mesh_1406F3B50::sub_0000000140710AE0() const
{
    Bounds_1406F3B50 t;
    if (!pData)
    {
        t.vMin = g_00000001415781A0;
        t.vMax = g_00000001415781A0;
    }
    else
    {
        t.vMin = VectorSet(pData->aMin);
        t.vMax = VectorSet(pData->aMax);
    }
    __m128* const pMin = &t.vMin;
    __m128* const pMax = &t.vMax;
    Scale(pMin, &vScale);
    Scale(pMax, &vScale);
    return t;
}
}
struct Compound_1406F3B50
{
    char aUnk0x00[0x30];                    // 0x00

    Bounds_1406F3B50 sub_0000000140719FF0(const Transform_1406F1550* pTransform) const;   // 0x0000000140719FF0
};
template<class T> struct Pool_1406F3B50
{
    T* pItems;                              // 0x00
    char aUnk0x08[0x10];                    // 0x08
};
struct Fixture_1406F1550
{
    Bounds_1406F3B50 tBounds;               // 0x00
    char nShape;                            // 0x20
    int nItem;                              // 0x24
};
struct World_1406F1550
{
    char aUnk0x000[0x640];                  // 0x000
    Pool_1406F3B50<Sphere_1406F3B50> tSpheres;       // 0x640
    Pool_1406F3B50<Capsule_1406F3B50> tCapsules;     // 0x658
    Pool_1406F3B50<Hull_1406F3B50> tHulls;           // 0x670
    Pool_1406F3B50<Mesh_1406F3B50> tMeshes;          // 0x688
    Pool_1406F3B50<Compound_1406F3B50> tCompounds;   // 0x6A0
};

static const __m128 g_0000000141578360 = { 3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f };   // 0x0000000141578360
extern const __m128 g_00000001415781D0;   // 0x00000001415781D0

inline __m128 Abs(__m128 v)
{
    const __m128i vZero = _mm_setzero_si128();
    const __m128i vMask = _mm_srli_epi32(_mm_cmpeq_epi32(vZero, vZero), 1);
    return _mm_and_ps(v, _mm_castsi128_ps(vMask));
}
inline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
inline __m128 TransformPoint(const Transform_1406F1550& m, __m128 v)
{
    __m128 r = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0)), m.vX), m.vPosition);
    r = _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)), m.vY));
    return _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)), m.vZ));
}
inline __m128 TransformVector(const Transform_1406F1550& m, __m128 v)
{
    __m128 r = _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0)), m.vX);
    r = _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)), m.vY));
    return _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)), m.vZ));
}
inline __m128 Min(__m128 a, __m128 b) { return _mm_min_ps(a, b); }
inline __m128 Max(__m128 a, __m128 b) { return _mm_max_ps(a, b); }
__declspec(safebuffers) __forceinline Bounds_1406F3B50 GetBounds(const Sphere_1406F3B50* pSphere, const Transform_1406F1550& tFrom, const Transform_1406F1550& tTo)
{
    const __m128 vRadius = _mm_set1_ps(pSphere->fRadius);
    const __m128 vFrom = TransformPoint(tFrom, pSphere->vCenter);
    const __m128 vTo = TransformPoint(tTo, pSphere->vCenter);
    const __m128 vMax = _mm_add_ps(Max(vFrom, vTo), vRadius);
    const __m128 vMin = _mm_sub_ps(Min(vFrom, vTo), vRadius);
    return Bounds_1406F3B50(vMin, vMax);
}
__declspec(safebuffers) __forceinline Bounds_1406F3B50 GetBounds(const Capsule_1406F3B50* pCapsule, const Transform_1406F1550& tFrom, const Transform_1406F1550& tTo)
{
    const __m128 vFromStart = TransformPoint(tFrom, pCapsule->vStart);
    const __m128 vFromEnd = TransformPoint(tFrom, pCapsule->vEnd);
    const __m128 vToStart = TransformPoint(tTo, pCapsule->vStart);
    const __m128 vToEnd = TransformPoint(tTo, pCapsule->vEnd);
    const __m128 vRadius = _mm_set1_ps(pCapsule->fRadius);
    const __m128 vMax = Max(Max(vFromStart, vFromEnd), Max(vToStart, vToEnd));
    const __m128 vMin = Min(Min(vFromStart, vFromEnd), Min(vToStart, vToEnd));
    return Bounds_1406F3B50(_mm_sub_ps(vMin, vRadius), _mm_add_ps(vMax, vRadius));
}
__declspec(safebuffers) __forceinline Bounds_1406F3B50 GetBounds(const Hull_1406F3B50* pHull, const Transform_1406F1550& tFrom, const Transform_1406F1550& tTo)
{
    __m128 vMin = g_0000000141578360;
    __m128 vMax = Negate(g_0000000141578360);
    const int nPoints = pHull->nPoints;
    for (int i = 0; i < nPoints; ++i)
    {
        const __m128 vPoint = pHull->pPoints[i];
        const __m128 vFrom = TransformPoint(tFrom, vPoint);
        const __m128 vTo = TransformPoint(tTo, vPoint);
        vMin = _mm_min_ps(_mm_min_ps(vMin, vFrom), vTo);
        vMax = _mm_max_ps(_mm_max_ps(vMax, vFrom), vTo);
    }
    const __m128 vMargin = _mm_set1_ps(0.032808397f);
    return Bounds_1406F3B50(_mm_sub_ps(vMin, vMargin), _mm_add_ps(vMax, vMargin));
}
__declspec(safebuffers) __forceinline Bounds_1406F3B50 Transform(Bounds_1406F3B50 tBounds, const Transform_1406F1550& tTransform)
{
    const __m128 vCenter = _mm_mul_ps(_mm_add_ps(tBounds.vMax, tBounds.vMin), g_00000001415781D0);
    const __m128 vHalf = _mm_mul_ps(_mm_sub_ps(tBounds.vMax, tBounds.vMin), g_00000001415781D0);
    Transform_1406F1550 tAbs = tTransform;
    tAbs.vX = Abs(tAbs.vX);
    tAbs.vY = Abs(tAbs.vY);
    tAbs.vZ = Abs(tAbs.vZ);
    const __m128 vExtent = TransformVector(tAbs, vHalf);
    const __m128 vMiddle = TransformPoint(tTransform, vCenter);
    const __m128 vMax = _mm_add_ps(vMiddle, vExtent);
    const __m128 vMin = _mm_sub_ps(vMiddle, vExtent);
    return Bounds_1406F3B50(vMin, vMax);
}
__declspec(safebuffers) __forceinline Bounds_1406F3B50 GetBounds(Mesh_1406F3B50* pMesh, const Transform_1406F1550& tFrom, const Transform_1406F1550& tTo)
{
    const Bounds_1406F3B50 tBounds = pMesh->sub_0000000140710AE0();
    const Bounds_1406F3B50 a = Transform(tBounds, tFrom);
    const Bounds_1406F3B50 b = Transform(tBounds, tTo);
    const __m128 vMax = _mm_max_ps(a.vMax, b.vMax);
    const __m128 vMin = _mm_min_ps(a.vMin, b.vMin);
    return Bounds_1406F3B50(vMin, vMax);
}

// Works out the bounds of a fixture that moves from one place in the world to another.
// 0x00000001406F3E10
__declspec(safebuffers) void sub_00000001406F3E10(Fixture_1406F1550* pFixture, World_1406F1550* pWorld, const Transform_1406F1550* pFrom, const Transform_1406F1550* pTo)
{
    switch (pFixture->nShape)
    {
    case 0:
        pFixture->tBounds = GetBounds(&pWorld->tSpheres.pItems[pFixture->nItem], *pFrom, *pTo);
        break;
    case 1:
        pFixture->tBounds = GetBounds(&pWorld->tCapsules.pItems[pFixture->nItem], *pFrom, *pTo);
        break;
    case 2:
        pFixture->tBounds = GetBounds(&pWorld->tHulls.pItems[pFixture->nItem], *pFrom, *pTo);
        break;
    case 3:
        pFixture->tBounds = GetBounds(&pWorld->tMeshes.pItems[pFixture->nItem], *pFrom, *pTo);
        break;
    }
}
