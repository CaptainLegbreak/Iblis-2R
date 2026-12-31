#include <emmintrin.h>
#include <string.h>
// 0x14071DED0 with its own body, from its matched source: the link had seen it, and with a bare declaration the frame is laid
// out differently.
namespace callee
{

struct Proxy_14071DED0
{
    const __m128* pPoints;                  // 0x00
    int nPoints;                            // 0x08
    __m128 vRadius;                         // 0x10

    Proxy_14071DED0() {}
    void Set(const __m128* p, int n, __m128 v)
    {
        pPoints = p;
        nPoints = n;
        vRadius = v;
    }
};
struct Pose_14071DED0
{
    __m128 vPosition;                       // 0x00
    __m128 vRotation;                       // 0x10
};
// What the general shape cast works on.
struct CastPair_14071DED0
{
    Proxy_14071DED0 tProxy0;                // 0x00
    Proxy_14071DED0 tProxy1;                // 0x20
    Pose_14071DED0 tPose0;                  // 0x40
    Pose_14071DED0 tPose1;                  // 0x60
    __m128 vMove;                           // 0x80
    __m128 vMaxFraction;                    // 0x90
    bool bEncroach;                         // 0xA0
    bool bUnk0xA1;                          // 0xA1

    CastPair_14071DED0() : bEncroach(false), bUnk0xA1(false) {}
};
static const __m128 g_00000001415C35D0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415C35D0
static const __m128 g_00000001415C35E0 = { 0.0f, 0.0f, 0.0f, 1.0f };   // 0x00000001415C35E0
static const __m128 g_0000000141578370 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141578370
static const __m128 g_0000000141578350 = { 1.0f, 1.0f, 1.0f, 1.0f };   // 0x0000000141578350
static const __m128 g_0000000141578420 = _mm_castsi128_ps(_mm_set1_epi32(0x3C866219));   // 0x0000000141578420
static const __m128 g_0000000141578400 = _mm_castsi128_ps(_mm_set1_epi32(0x34000000));   // 0x0000000141578400
static const __m128 g_0000000141578410 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141578410
static const __m128 g_00000001415780A0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415780A0
struct CastHit_14071DED0
{
    __m128 vPoint;                          // 0x00
    __m128 vNormal;                         // 0x10
    __m128 vFraction;                       // 0x20
    int nIterations;                        // 0x30
    int nUnk0x34;                           // 0x34

    CastHit_14071DED0() : vPoint(g_0000000141578370), vNormal(g_0000000141578370), vFraction(g_0000000141578350), nIterations(0), nUnk0x34(0) {}
};
struct Triangle_14071DED0
{
    __m128 aPoints[3];                      // 0x00
    char aUnk0x30[0x50];                    // 0x30
    unsigned short nIndex;                  // 0x80
    unsigned short nMaterial;               // 0x82
};
// A shape swept from one place to another: a ball, or the points of a hull with a radius around them.
struct CastInput_14071DED0
{
    __m128 vOrigin;                         // 0x00
    __m128 vTarget;                         // 0x10
    __m128 vMaxFraction;                    // 0x20
    const __m128* pPoints;                  // 0x30
    int nPoints;                            // 0x38
    __m128 vRotation;                       // 0x40
    __m128 vRadius;                         // 0x50
    char aUnk0x60[0x12];                    // 0x60
    bool bEncroach;                         // 0x72
};
struct CastResult_14071DED0
{
    __m128 vPoint;                          // 0x00
    __m128 vNormal;                         // 0x10
    __m128 vFraction;                       // 0x20
    int nChild;                             // 0x30
    unsigned short nIndex;                  // 0x34
    unsigned short nMaterial;               // 0x36
    short nBone;                            // 0x38
    int nUnk0x3C;                           // 0x3C
    int nUnk0x40;                           // 0x40
};

bool sub_00000001407188D0(CastHit_14071DED0* pHit, const CastPair_14071DED0* pPair);   // 0x00000001407188D0

inline __m128 Splat(float f) { return _mm_set1_ps(f); }
inline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, 0); }
inline __m128 DotScalar(__m128 a, __m128 b)
{
    const __m128 v = _mm_mul_ps(a, b);
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    const __m128 z = _mm_shuffle_ps(y, y, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(_mm_add_ss(v, y), z);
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
inline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
inline __m128 Sub(__m128 a, __m128 b) { return _mm_sub_ps(a, b); }
inline __m128 Min3(__m128 a, __m128 b, __m128 c) { return _mm_min_ps(_mm_min_ps(a, b), c); }
inline bool IsLess(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmplt_ps(a, b)) == 15; }
inline bool IsLessOrEqual(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmple_ps(a, b)) == 15; }
inline __m128 Normalize(__m128 v)
{
    __m128 t = DotScalar(v, v);
    t = _mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(t));
    return _mm_mul_ps(_mm_shuffle_ps(t, t, 0), v);
}
inline __m128 TripleProduct(__m128 a, __m128 b, __m128 c)
{
    const __m128 c0 = _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 b0 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 1, 0, 2));
    const __m128 c1 = _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 1, 0, 2));
    const __m128 v = _mm_mul_ps(a, _mm_sub_ps(_mm_mul_ps(c1, b0), _mm_mul_ps(b1, c0)));
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

// Sweeps a shape against a triangle: a very small ball as a ray, anything else with the general shape cast.
// 0x000000014071DED0
__declspec(noinline) bool sub_000000014071DED0(const Triangle_14071DED0* pTriangle, CastResult_14071DED0* pResult, const CastInput_14071DED0* pInput)
{
    if (IsLessOrEqual(pInput->vRadius, g_0000000141578420) && !pInput->nPoints)
    {
        __m128 vOrigin = pInput->vOrigin;
        __m128 vTarget = pInput->vTarget;
        __m128 v0 = pTriangle->aPoints[0];
        __m128 v1 = pTriangle->aPoints[1];
        __m128 v2 = pTriangle->aPoints[2];
        const __m128 vMove = _mm_sub_ps(vTarget, vOrigin);
        const __m128 vOut0 = Sub(v0, vOrigin);
        const __m128 vOut1 = Sub(v1, vOrigin);
        const __m128 vOut2 = Sub(v2, vOrigin);
        const __m128 vVolume0 = TripleProduct(vMove, vOut2, vOut1);
        const __m128 vVolume1 = TripleProduct(vMove, vOut0, vOut2);
        const __m128 vVolume2 = TripleProduct(vMove, vOut1, vOut0);
        if (IsLess(Min3(vVolume0, vVolume1, vVolume2), g_00000001415780A0))
            return false;
        const __m128 vEdge1 = _mm_sub_ps(v1, v0);
        const __m128 vEdge2 = _mm_sub_ps(v2, v0);
        const __m128 vNormal = Cross(vEdge1, vEdge2);
        const __m128 vDivisor = Negate(Dot(vMove, vNormal));
        if (IsLess(vDivisor, g_0000000141578400))
            return false;
        const __m128 vFraction = _mm_div_ps(Negate(Dot(vOut0, vNormal)), vDivisor);
        if (IsLessOrEqual(g_0000000141578410, vFraction) && IsLessOrEqual(vFraction, pInput->vMaxFraction))
        {
            pResult->vPoint = _mm_add_ps(vOrigin, _mm_mul_ps(vFraction, vMove));
            pResult->vFraction = vFraction;
            pResult->vNormal = Normalize(vNormal);
            pResult->nMaterial = pTriangle->nMaterial;
            pResult->nIndex = pTriangle->nIndex;
            pResult->nChild = -1;
            pResult->nBone = -1;
            pResult->nUnk0x40 = 0;
            pResult->nUnk0x3C = 0;
            return true;
        }
    }
    else
    {
        CastPair_14071DED0 tPair;
        tPair.tProxy0.Set(pTriangle->aPoints, 3, Splat(0.032808397f));
        tPair.tPose0.vPosition = g_00000001415C35D0;
        tPair.tPose0.vRotation = g_00000001415C35E0;
        const __m128 vRadius = _mm_max_ps(Splat(0.032808397f), pInput->vRadius);
        if (!pInput->nPoints)
        {
            tPair.tProxy1.Set(&pInput->vOrigin, 1, vRadius);
            tPair.tPose1.vPosition = g_00000001415C35D0;
            tPair.tPose1.vRotation = g_00000001415C35E0;
        }
        else
        {
            tPair.tProxy1.Set(pInput->pPoints, pInput->nPoints, vRadius);
            tPair.tPose1.vPosition = pInput->vOrigin;
            tPair.tPose1.vRotation = pInput->vRotation;
        }
        tPair.vMove = _mm_sub_ps(pInput->vTarget, pInput->vOrigin);
        tPair.vMaxFraction = pInput->vMaxFraction;
        tPair.bEncroach = pInput->bEncroach;
        CastHit_14071DED0 tHit;
        if (sub_00000001407188D0(&tHit, &tPair))
        {
            pResult->vPoint = tHit.vPoint;
            pResult->vNormal = tHit.vNormal;
            pResult->vFraction = tHit.vFraction;
            pResult->nMaterial = 0;
            pResult->nIndex = 0;
            pResult->nChild = -1;
            pResult->nBone = -1;
            pResult->nUnk0x40 = 0;
            pResult->nUnk0x3C = 0;
            return true;
        }
    }
    return false;
}
}

struct Pair_14071AF00
{
    int nA;                                 // 0x00
    int nB;                                 // 0x04

    Pair_14071AF00() {}
    void Clear()
    {
        nB = -1;
        nA = -1;
    }
};
struct Triangle_14071DED0
{
    __m128 aPoints[3];                      // 0x00
    __m128 aNormals[3];                     // 0x30
    Pair_14071AF00 aNeighbours[3];          // 0x60
    unsigned short nFlags;                  // 0x78
    bool b7A;                               // 0x7A
    int n7C;                                // 0x7C
    unsigned short nIndex;                  // 0x80
    unsigned short nMaterial;               // 0x82
    unsigned short nOwner;                  // 0x84

    Triangle_14071DED0();
};
struct CastInput_14071DED0
{
    __m128 vOrigin;                         // 0x00
    __m128 vTarget;                         // 0x10
    __m128 vMaxFraction;                    // 0x20
    const __m128* pPoints;                  // 0x30
    int nPoints;                            // 0x38
    __m128 vRotation;                       // 0x40
    __m128 vRadius;                         // 0x50
    char aUnk0x60[0x12];                    // 0x60
    bool bEncroach;                         // 0x72
};
struct CastResult_14071DED0
{
    __m128 vPoint;                          // 0x00
    __m128 vNormal;                         // 0x10
    __m128 vFraction;                       // 0x20
    int nChild;                             // 0x30
    unsigned short nIndex;                  // 0x34
    unsigned short nMaterial;               // 0x36
    short nBone;                            // 0x38
    int nUnk0x3C;                           // 0x3C
    int nUnk0x40;                           // 0x40

    CastResult_14071DED0();
};
struct Bounds_14071A150
{
    __m128 vLower;                          // 0x00
    __m128 vUpper;                          // 0x10
};
// The box around a swept shape, and what the test of a segment against a box needs.
struct Sweep_14071AF00
{
    Bounds_14071A150 tBounds;               // 0x00
    __m128 vDirection;                      // 0x20
    __m128 vAbsDirection;                   // 0x30
    __m128 vExtent;                         // 0x40
};
struct Cell_14071AF00
{
    float fHeight;                          // 0x00
    unsigned short nIndex;                  // 0x04
    unsigned char nMaterial;                // 0x06
    unsigned char nType;                    // 0x07
};
struct HeightField_14071AF00
{
    int nColumns;                           // 0x00
    int nRows;                              // 0x04
    float fCellSize;                        // 0x08
    char aUnk0x0C[4];                       // 0x0C
    unsigned short nMaterial;               // 0x10
    char aUnk0x12[6];                       // 0x12
    const Cell_14071AF00* pCells;           // 0x18
    unsigned short (*pGetMaterial)(const HeightField_14071AF00* pField, int nTriangle, unsigned char nMaterial);   // 0x20

    float GetHeight(int nColumn, int nRow) const { return pCells[(int)((unsigned int)nRows * nColumn + (unsigned int)nRow)].fHeight; }
};

static const __m128 g_00000001415770B0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415770B0
static const __m128 g_0000000141576D50 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141576D50
static const __m128 g_0000000141577E40 = { 0.5f, 0.5f, 0.5f, 0.5f };   // 0x0000000141577E40
static const __m128 g_0000000141578330 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141578330

inline Triangle_14071DED0::Triangle_14071DED0()
{
    aNormals[0] = g_00000001415770B0;
    aNormals[1] = g_00000001415770B0;
    aNormals[2] = g_00000001415770B0;
    n7C = -1;
    aNeighbours[0].Clear();
    aNeighbours[1].Clear();
    aNeighbours[2].Clear();
    nFlags = 0;
    b7A = false;
    nIndex = 0;
    nMaterial = 0;
    nOwner = 0xFFFF;
}
inline CastResult_14071DED0::CastResult_14071DED0()
    : vPoint(g_0000000141576D50), vNormal(g_0000000141576D50), vFraction(g_0000000141576D50), nChild(-1), nIndex(0), nMaterial(0), nBone(-1), nUnk0x3C(0), nUnk0x40(0)
{
}
inline __m128 Add(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
inline __m128 Sub(__m128 a, __m128 b) { return _mm_sub_ps(a, b); }
inline __m128 Mul(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }
inline __m128 Yzx(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 0, 2, 1)); }
inline __m128 Zxy(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 1, 0, 2)); }
inline __m128 Cross(__m128 a, __m128 b)
{
    __m128 a1 = Yzx(a);
    __m128 b1 = Yzx(b);
    a1 = _mm_mul_ps(a1, b);
    b1 = _mm_mul_ps(a, b1);
    __m128 c = _mm_sub_ps(b1, a1);
    return Yzx(c);
}
inline __m128 Abs(__m128 v)
{
    const __m128i vZero = _mm_setzero_si128();
    return _mm_and_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_cmpeq_epi32(vZero, vZero), 1)), v);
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
inline bool Overlaps(const Bounds_14071A150& a, const Bounds_14071A150& b)
{
    const __m128 v0 = _mm_sub_ps(b.vUpper, a.vLower);
    const __m128 v1 = _mm_sub_ps(a.vUpper, b.vLower);
    return (_mm_movemask_ps(_mm_or_ps(v0, v1)) & 7) == 0;
}
inline __m128 GetCenter(const Bounds_14071A150& t) { return Mul(Add(t.vUpper, t.vLower), g_0000000141577E40); }
inline __m128 GetHalfSize(const Bounds_14071A150& t) { return Mul(Sub(t.vUpper, t.vLower), g_0000000141577E40); }
inline bool AnyGreater3(__m128 a, __m128 b) { return (_mm_movemask_ps(_mm_cmplt_ps(b, a)) & 7) != 0; }
inline __m128 SupportAcross(__m128 vHalfSize, __m128 vAbsDirection)
{
    return Add(Mul(Yzx(vAbsDirection), Zxy(vHalfSize)), Mul(Zxy(vAbsDirection), Yzx(vHalfSize)));
}


// Casts a shape against the two triangles of one cell of a height field; the result says whether it hit.
// 0x000000014071AF00
bool sub_000000014071AF00(const HeightField_14071AF00* pField, CastResult_14071DED0* pResult, const CastInput_14071DED0* pInput, const Sweep_14071AF00* pSweep, int nColumn, int nRow)
{
    if (nColumn < 0 || pField->nColumns <= nColumn || nRow < 0 || pField->nRows <= nRow)
        return false;
    const int nStart = pField->nRows * nColumn;
    const Cell_14071AF00 tCell = pField->pCells[nStart + nRow];
    const int nType = tCell.nType;
    if (nType == 4)
        return false;
    const int nNextColumn = nColumn + 1;
    const int nNextRow = nRow + 1;
    const float f00 = pField->GetHeight(nColumn, nRow);
    const float f01 = pField->GetHeight(nColumn, nNextRow);
    const float f10 = pField->GetHeight(nNextColumn, nRow);
    const float f11 = pField->GetHeight(nNextColumn, nNextRow);
    const float x0 = (float)nColumn * pField->fCellSize;
    const float y0 = (float)nRow * pField->fCellSize;
    const float x1 = x0 + pField->fCellSize;
    const float y1 = y0 + pField->fCellSize;
    const __m128 v00 = VectorSet(x0, y0, f00, 0.0f);
    const __m128 v01 = VectorSet(x0, y1, f01, 0.0f);
    const __m128 v10 = VectorSet(x1, y0, f10, 0.0f);
    const __m128 v11 = VectorSet(x1, y1, f11, 0.0f);
    Bounds_14071A150 tBounds;
    tBounds.vLower = _mm_min_ps(_mm_min_ps(v00, v01), _mm_min_ps(v10, v11));
    tBounds.vUpper = _mm_max_ps(_mm_max_ps(v00, v01), _mm_max_ps(v10, v11));
    tBounds.vLower = Sub(tBounds.vLower, pSweep->vExtent);
    tBounds.vUpper = Add(tBounds.vUpper, pSweep->vExtent);
    if (!Overlaps(tBounds, pSweep->tBounds))
        return false;
    const __m128 vHalfSize = GetHalfSize(tBounds);
    const __m128 vCenter = GetCenter(tBounds);
    const __m128 vToOrigin = Sub(pInput->vOrigin, vCenter);
    const __m128 vSupport = SupportAcross(vHalfSize, pSweep->vAbsDirection);
    const __m128 vDistance = Abs(Cross(vToOrigin, pSweep->vDirection));
    if (AnyGreater3(Sub(vDistance, vSupport), g_0000000141578330))
        return false;
    bool bHit = false;
    CastInput_14071DED0 tInput = *pInput;
    int nTriangle = 0;
    bool bPositive;
    if (!nType)
        bPositive = (nColumn & 1) == (nRow & 1);
    else if (nType == 1)
        bPositive = true;
    else
        bPositive = false;
    if (bPositive)
    {
        {
            Triangle_14071DED0 tTriangle;
            tTriangle.aPoints[0] = v00;
            tTriangle.aPoints[1] = v10;
            tTriangle.aPoints[2] = v11;
            CastResult_14071DED0 tResult;
            if (callee::sub_000000014071DED0(reinterpret_cast<const callee::Triangle_14071DED0*>(&tTriangle), reinterpret_cast<callee::CastResult_14071DED0*>(&tResult), reinterpret_cast<const callee::CastInput_14071DED0*>(&tInput)))
            {
                bHit = true;
                *pResult = tResult;
                nTriangle = ((pField->nRows - 1) * nColumn + nRow) << 1;
                tInput.vMaxFraction = tResult.vFraction;
            }
        }
        {
            Triangle_14071DED0 tTriangle;
            tTriangle.aPoints[0] = v00;
            tTriangle.aPoints[1] = v11;
            tTriangle.aPoints[2] = v01;
            CastResult_14071DED0 tResult;
            if (callee::sub_000000014071DED0(reinterpret_cast<const callee::Triangle_14071DED0*>(&tTriangle), reinterpret_cast<callee::CastResult_14071DED0*>(&tResult), reinterpret_cast<const callee::CastInput_14071DED0*>(&tInput)))
            {
                bHit = true;
                *pResult = tResult;
                nTriangle = ((pField->nRows - 1) * nColumn + nRow) * 2 + 1;
                tInput.vMaxFraction = tResult.vFraction;
            }
        }
    }
    else
    {
        {
            Triangle_14071DED0 tTriangle;
            tTriangle.aPoints[0] = v00;
            tTriangle.aPoints[1] = v10;
            tTriangle.aPoints[2] = v01;
            CastResult_14071DED0 tResult;
            if (callee::sub_000000014071DED0(reinterpret_cast<const callee::Triangle_14071DED0*>(&tTriangle), reinterpret_cast<callee::CastResult_14071DED0*>(&tResult), reinterpret_cast<const callee::CastInput_14071DED0*>(&tInput)))
            {
                bHit = true;
                *pResult = tResult;
                nTriangle = ((pField->nRows - 1) * nColumn + nRow) << 1;
                tInput.vMaxFraction = tResult.vFraction;
            }
        }
        {
            Triangle_14071DED0 tTriangle;
            tTriangle.aPoints[0] = v10;
            tTriangle.aPoints[1] = v11;
            tTriangle.aPoints[2] = v01;
            CastResult_14071DED0 tResult;
            if (callee::sub_000000014071DED0(reinterpret_cast<const callee::Triangle_14071DED0*>(&tTriangle), reinterpret_cast<callee::CastResult_14071DED0*>(&tResult), reinterpret_cast<const callee::CastInput_14071DED0*>(&tInput)))
            {
                bHit = true;
                *pResult = tResult;
                nTriangle = ((pField->nRows - 1) * nColumn + nRow) * 2 + 1;
                tInput.vMaxFraction = tResult.vFraction;
            }
        }
    }
    if (bHit)
    {
        pResult->nChild = nTriangle;
        pResult->nIndex = tCell.nIndex;
        if (pField->pGetMaterial)
            pResult->nMaterial = pField->pGetMaterial(pField, nTriangle, tCell.nMaterial);
        else
            pResult->nMaterial = pField->nMaterial;
        pResult->nBone = -1;
    }
    pResult->nUnk0x40 = 1;
    pResult->nUnk0x3C = 0;
    return bHit;
}
