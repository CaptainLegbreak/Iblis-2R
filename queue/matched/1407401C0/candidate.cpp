#include <xmmintrin.h>

// Which corner a contact point is: the two edges that meet there, one byte each, and which side each is from.
union Feature_140743A10
{
    unsigned long long n;                   // 0x00
    unsigned char a[8];                     // 0x00
};
struct ClipPoint_140743A10
{
    __m128 vPosition;                       // 0x00
    int nEdge;                              // 0x10
    Feature_140743A10 tFeature;             // 0x18
};
static const __m128 g_00000001415780A0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415780A0
static const __m128 g_00000001415782B0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415782B0

inline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, 0); }
inline __m128 DotScalar(__m128 a, __m128 b)
{
    const __m128 v = _mm_mul_ps(a, b);
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    const __m128 z = _mm_shuffle_ps(y, y, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(_mm_add_ss(v, y), z);
}
inline __m128 Dot(__m128 a, __m128 b) { return SplatX(DotScalar(a, b)); }
inline bool IsLess(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmplt_ps(a, b)) == 15; }
inline bool IsLessOrEqual(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmple_ps(a, b)) == 15; }
// Where the way from a to b crosses the plane that they are vA and vB from.
inline __m128 Cut(__m128 a, __m128 b, __m128 vA, __m128 vB)
{
    const __m128 t = _mm_div_ps(vA, _mm_sub_ps(vA, vB));
    return _mm_add_ps(a, _mm_mul_ps(t, _mm_sub_ps(b, a)));
}

// Clips a polygon, a line or a point by a plane: keeps what lies below it and adds a point where an edge crosses it.
// 0x00000001407401C0
int sub_00000001407401C0(ClipPoint_140743A10* pOut, const ClipPoint_140743A10* pIn, int nCount, __m128 vNormal, __m128 vOffset, int nEdge)
{
    int nOut = 0;
    if (nCount > 2)
    {
        int nLast = nCount - 1;
        for (int i = 0; i < nCount; ++i)
        {
            const ClipPoint_140743A10* const p0 = &pIn[nLast];
            const ClipPoint_140743A10* const p1 = &pIn[i];
            const __m128 v0 = _mm_sub_ps(Dot(vNormal, p0->vPosition), vOffset);
            const __m128 v1 = _mm_sub_ps(Dot(vNormal, p1->vPosition), vOffset);
            if (IsLessOrEqual(v0, g_00000001415782B0))
                pOut[nOut++] = *p0;
            if (IsLess(_mm_mul_ps(v0, v1), g_00000001415780A0))
            {
                ClipPoint_140743A10& t = pOut[nOut];
                t.vPosition = Cut(p0->vPosition, p1->vPosition, v0, v1);
                t.tFeature.n = 0;
                t.tFeature.a[0] = static_cast<unsigned char>(nEdge);
                t.tFeature.a[1] = static_cast<unsigned char>(p0->nEdge);
                t.tFeature.a[2] = 1;
                t.tFeature.a[3] = 1;
                pOut[nOut].nEdge = p0->nEdge;
                ++nOut;
            }
            nLast = i;
        }
    }
    else if (nCount == 2)
    {
        const __m128 v0 = _mm_sub_ps(Dot(vNormal, pIn[0].vPosition), vOffset);
        const __m128 v1 = _mm_sub_ps(Dot(vNormal, pIn[1].vPosition), vOffset);
        if (IsLessOrEqual(v0, g_00000001415782B0))
            pOut[nOut++] = pIn[0];
        if (IsLessOrEqual(v1, g_00000001415782B0))
            pOut[nOut++] = pIn[1];
        if (IsLess(_mm_mul_ps(v0, v1), g_00000001415780A0))
        {
            ClipPoint_140743A10& t = pOut[nOut];
            t.vPosition = Cut(pIn[0].vPosition, pIn[1].vPosition, v0, v1);
            t.tFeature.n = 0;
            t.tFeature.a[0] = static_cast<unsigned char>(nEdge);
            t.tFeature.a[1] = static_cast<unsigned char>(pIn[0].nEdge);
            t.tFeature.a[2] = 1;
            t.tFeature.a[3] = 1;
            ++nOut;
        }
    }
    else if (nCount == 1)
    {
        const __m128 v0 = _mm_sub_ps(Dot(vNormal, pIn[0].vPosition), vOffset);
        if (IsLessOrEqual(v0, g_00000001415782B0))
        {
            pOut[nOut++] = pIn[0];
        }
    }
    return nOut;
}
