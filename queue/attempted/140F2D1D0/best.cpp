extern "C" void* memcpy(void* pTo, const void* pFrom, unsigned long long nSize);
#pragma intrinsic(memcpy)
struct Vec2_140F2D1D0
{
    float v[2];
};
template <class T> struct List
{
    T* pData;                               // 0x00
};
struct Scalar { float v; };
inline Scalar Make(float f) { Scalar t; t.v = f; return t; }
#define X v[0]
#define Y v[1]
inline Vec2_140F2D1D0 Hermite(const Vec2_140F2D1D0& a, const Vec2_140F2D1D0& b, const Vec2_140F2D1D0& c, const Vec2_140F2D1D0& d, float t)
{
    const Scalar st2 = Make(t * t);
    const float t2 = st2.v;
    const Scalar st3 = Make(t2 * t);
    const float& t3 = st3.v;
    const float s = t - t2;
    const Scalar sh11 = Make(t3 - t2);
    const float& h11 = sh11.v;
    const Scalar sh10 = Make(s + h11);
    const float& h10 = sh10.v;
    const Scalar sh01 = Make(t2 - (h11 + h11));
    const float& h01 = sh01.v;
    Vec2_140F2D1D0 e;
    e.v[0] = b.v[0] - a.v[0];
    e.v[1] = b.v[1] - a.v[1];
    Vec2_140F2D1D0 r;
    for (int i = 0; i < 2; ++i)
        r.v[i] = (d.v[i] + e.v[i]) * h11 + (c.v[i] + e.v[i]) * h10 + (e.v[i] * h01 + a.v[i]);
    return r;
}
inline Vec2_140F2D1D0 Lerp(const Vec2_140F2D1D0& a, const Vec2_140F2D1D0& b, const float& t)
{
    Vec2_140F2D1D0 r;
    for (int i = 0; i < 2; ++i)
        r.v[i] = (b.v[i] - a.v[i]) * t + a.v[i];
    return r;
}

// Samples a curve of 2D points for a list of indices: the point itself, a straight blend with the next one, or a curved one with the tangents.
// 0x0000000140F2D1D0
void sub_0000000140F2D1D0(const Vec2_140F2D1D0* pFrom, const Vec2_140F2D1D0* pTo, const Vec2_140F2D1D0* pTangentFrom, const Vec2_140F2D1D0* pTangentTo,
    const List<unsigned int>& tIndices, const List<float>& tBlend, Vec2_140F2D1D0* pOut, unsigned int nCount, int nKind)
{
    if (nCount == 0)
        return;
    if (nKind == 0)
    {
        for (unsigned int i = 0; i < nCount; ++i)
            memcpy(&pOut[i], &pFrom[tIndices.pData[i]], sizeof(pOut[i]));
    }
    else if (nKind == 3)
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const float t = tBlend.pData[i];
            const unsigned int n = tIndices.pData[i];
            pOut[i] = Hermite(pFrom[n], pTo[n], pTangentFrom[n], pTangentTo[n], t);
        }
    }
    else
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const unsigned int n = tIndices.pData[i];
            pOut[i] = Lerp(pFrom[n], pTo[n], tBlend.pData[i]);
        }
    }
}
