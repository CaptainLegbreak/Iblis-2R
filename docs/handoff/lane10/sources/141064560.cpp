// Each output point is the weighted sum of three source points: indices below the source's count read the vertex
// buffer, the ones above it read the points written before.
struct Vec3_141064560
{
    float a[3];
    Vec3_141064560() {}
    Vec3_141064560(float x, float y, float z) { a[0] = x; a[1] = y; a[2] = z; }
    Vec3_141064560(const Vec3_141064560& o) { for (int i = 0; i < 3; ++i) a[i] = o.a[i]; }
};
inline Vec3_141064560 operator*(const Vec3_141064560& t, float f) { return Vec3_141064560(t.a[0] * f, t.a[1] * f, t.a[2] * f); }
inline Vec3_141064560 operator+(Vec3_141064560 tA, const Vec3_141064560& tB) { return Vec3_141064560(tA.a[0] + tB.a[0], tA.a[1] + tB.a[1], tA.a[2] + tB.a[2]); }
struct VertexBuffer_141064560
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Blend_141064560
{
    unsigned int anIndices[3];              // 0x00
    float afWeights[3];                     // 0x0C
};
// 0x0000000141064560
void sub_0000000141064560(VertexBuffer_141064560* pSource, Vec3_141064560* pOut, unsigned int nCount, const Blend_141064560* pBlends)
{
    const unsigned int nSource = pSource->nCount;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        Vec3_141064560 tSum;
        for (int k = 0; k < 3; ++k)
            tSum.a[k] = 0.0f;
        for (int j = 0; j < 3; ++j)
        {
            unsigned int nIndex = pBlends[i].anIndices[j];
            float fWeight = pBlends[i].afWeights[j];
            Vec3_141064560 tPoint;
            if (nIndex < nSource)
            {
                const float* p = reinterpret_cast<const float*>(pSource->pData + nIndex * pSource->nStride);
                tPoint.a[2] = p[2];
                tPoint.a[1] = p[1];
                tPoint.a[0] = p[0];
            }
            else
            {
                const Vec3_141064560& t = pOut[nIndex - nSource];
                tPoint.a[2] = t.a[2];
                tPoint.a[1] = t.a[1];
                tPoint.a[0] = t.a[0];
            }
            Vec3_141064560 tNew = tPoint * fWeight;
            tSum = tNew + tSum;
        }
        pOut[i] = tSum;
    }
}
