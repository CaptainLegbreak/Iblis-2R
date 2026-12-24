// Each output point is the weighted sum of three source points: indices below the source's count read the vertex
// buffer, the ones above it read the points written before.
struct Vec3_140FE0290
{
    float a[3];
    Vec3_140FE0290() {}
    Vec3_140FE0290(float x, float y, float z) { a[0] = x; a[1] = y; a[2] = z; }
    Vec3_140FE0290(const Vec3_140FE0290& o) { for (int i = 0; i < 3; ++i) a[i] = o.a[i]; }
};
inline Vec3_140FE0290 operator*(const Vec3_140FE0290& t, float f) { return Vec3_140FE0290(t.a[0] * f, t.a[1] * f, t.a[2] * f); }
inline Vec3_140FE0290 operator+(Vec3_140FE0290 tA, const Vec3_140FE0290& tB) { return Vec3_140FE0290(tA.a[0] + tB.a[0], tA.a[1] + tB.a[1], tA.a[2] + tB.a[2]); }
struct VertexBuffer_140FE0290
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Blend_140FE0290
{
    unsigned int anIndices[3];              // 0x00
    float afWeights[3];                     // 0x0C
};
// 0x0000000140FE0290
void sub_0000000140FE0290(VertexBuffer_140FE0290* pSource, Vec3_140FE0290* pOut, unsigned int nCount, const Blend_140FE0290* pBlends)
{
    const unsigned int nSource = pSource->nCount;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        Vec3_140FE0290 tSum;
        for (int k = 0; k < 3; ++k)
            tSum.a[k] = 0.0f;
        for (int j = 0; j < 3; ++j)
        {
            unsigned int nIndex = pBlends[i].anIndices[j];
            float fWeight = pBlends[i].afWeights[j];
            Vec3_140FE0290 tPoint;
            if (nIndex < nSource)
            {
                const float* p = reinterpret_cast<const float*>(pSource->pData + nIndex * pSource->nStride);
                tPoint.a[2] = p[2];
                tPoint.a[1] = p[1];
                tPoint.a[0] = p[0];
            }
            else
            {
                const Vec3_140FE0290& t = pOut[nIndex - nSource];
                tPoint.a[2] = t.a[2];
                tPoint.a[1] = t.a[1];
                tPoint.a[0] = t.a[0];
            }
            Vec3_140FE0290 tNew = tPoint * fWeight;
            tSum = tNew + tSum;
        }
        pOut[i] = tSum;
    }
}
