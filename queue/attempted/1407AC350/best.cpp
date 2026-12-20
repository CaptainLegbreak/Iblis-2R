#include <emmintrin.h>
#include <math.h>

struct ContactPoint_1407AC350
{
    __m128 tPosition;   // 0x00
    __m128 tData10;     // 0x10
    __m128 tData20;     // 0x20
};

struct Manifold_1407AC350
{
    ContactPoint_1407AC350 aPoints[4];   // 0x00
    __m128 tNormal;                       // 0xC0
    char aPadD0[0x26];
    unsigned short nPoints;               // 0xF6
};

static __forceinline float Dot3_1407AC350(__m128 a, __m128 b)
{
    __m128 p = _mm_mul_ps(a, b);
    return _mm_cvtss_f32(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(p, p, 0x55), _mm_shuffle_ps(p, p, 0x00)), _mm_shuffle_ps(p, p, 0xAA)));
}

static __forceinline __m128 Cross_1407AC350(__m128 a, __m128 b)
{
    __m128 c = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(a, a, 0xC9), b), _mm_mul_ps(a, _mm_shuffle_ps(b, b, 0xC9)));
    return _mm_shuffle_ps(c, c, 0xC9);
}

// Reduces a set of contact points to at most four: the extreme point along a direction in the contact plane,
// the point farthest from it, the point that spans the largest triangle with both, and the point farthest
// outside that triangle.
// 0x00000001407AC350
void sub_00000001407AC350(Manifold_1407AC350* pManifold, const ContactPoint_1407AC350* pPoints, int nCount)
{
    __m128 tNormal = pManifold->tNormal;
    __m128 tAbs = _mm_and_ps(tNormal, _mm_castsi128_ps(_mm_srli_epi32(_mm_set1_epi32(-1), 1)));
    __m128 tPerpA = _mm_set_ps(0.0f, -tNormal.m128_f32[1], tNormal.m128_f32[0], 0.0f);
    __m128 tPerpB = _mm_set_ps(0.0f, 0.0f, -tNormal.m128_f32[2], tNormal.m128_f32[1]);
    __m128 tMask = _mm_cmplt_ps(_mm_set1_ps(0.57735f), _mm_shuffle_ps(tAbs, tAbs, 0x55));
    __m128 tDirection = _mm_or_ps(_mm_and_ps(tMask, tPerpB), _mm_andnot_ps(tMask, tPerpA));
    tDirection = _mm_mul_ps(tDirection, _mm_set1_ps(1.0f / sqrtf(Dot3_1407AC350(tDirection, tDirection))));

    int nBest = -1;
    float fBest = -3.4028234663852886e+38f;
    for (int i = 0; i < nCount; ++i)
    {
        float fDot = Dot3_1407AC350(tDirection, pPoints[i].tPosition);
        if (fDot * 0.99f > fBest)
        {
            fBest = fDot;
            nBest = i;
        }
    }
    pManifold->aPoints[0] = pPoints[nBest];

    __m128 tFirst = pManifold->aPoints[0].tPosition;
    nBest = -1;
    fBest = -3.4028234663852886e+38f;
    for (int i = 0; i < nCount; ++i)
    {
        __m128 tDelta = _mm_sub_ps(pPoints[i].tPosition, tFirst);
        float fDistance = Dot3_1407AC350(tDelta, tDelta);
        if (fDistance * 0.99f > fBest)
        {
            fBest = fDistance;
            nBest = i;
        }
    }
    unsigned short nPoints = 1;
    if (!(0.004305563867092133f > fBest))
    {
        pManifold->aPoints[1] = pPoints[nBest];
        __m128 tEdge = _mm_sub_ps(pManifold->aPoints[1].tPosition, tFirst);
        nPoints = 2;
        nBest = -1;
        fBest = -3.4028234663852886e+38f;
        for (int i = 0; i < nCount; ++i)
        {
            float fArea = fabsf(Dot3_1407AC350(Cross_1407AC350(_mm_sub_ps(pPoints[i].tPosition, tFirst), tEdge), pManifold->tNormal));
            if (fArea * 0.99f > fBest)
            {
                fBest = fArea;
                nBest = i;
            }
        }
        if (!(0.004305563867092133f > fBest))
        {
            pManifold->aPoints[2] = pPoints[nBest];
            nPoints = 3;
            __m128 tSecond = pManifold->aPoints[1].tPosition;
            __m128 tThird = pManifold->aPoints[2].tPosition;
            float fArea = Dot3_1407AC350(Cross_1407AC350(_mm_sub_ps(tThird, tFirst), tEdge), pManifold->tNormal);
            float fInverse = 1.0f / fArea;
            __m128 tEdge1 = _mm_sub_ps(tThird, tSecond);
            __m128 tEdge2 = _mm_sub_ps(tFirst, tThird);
            nBest = -1;
            fBest = 3.4028234663852886e+38f;
            for (int i = 0; i < nCount; ++i)
            {
                __m128 tPoint = pPoints[i].tPosition;
                float f0 = Dot3_1407AC350(Cross_1407AC350(_mm_sub_ps(tPoint, tFirst), tEdge), pManifold->tNormal) * fInverse;
                float f1 = Dot3_1407AC350(Cross_1407AC350(_mm_sub_ps(tPoint, tSecond), tEdge1), pManifold->tNormal) * fInverse;
                float f2 = Dot3_1407AC350(Cross_1407AC350(_mm_sub_ps(tPoint, tThird), tEdge2), pManifold->tNormal) * fInverse;
                float fMin = f0 < f1 ? f0 : f1;
                if (f2 < fMin)
                    fMin = f2;
                if (fMin * 0.99f < fBest)
                {
                    fBest = fMin;
                    nBest = i;
                }
            }
            if (!(fBest > 0.0f) && !(0.004305563867092133f > fabsf(fArea * fBest)))
            {
                pManifold->aPoints[3] = pPoints[nBest];
                nPoints = 4;
            }
        }
    }
    pManifold->nPoints = nPoints;
}
