// Blends positions: each output point is the weighted sum of three points, each taken from the source vertex
// buffer when its index is below the buffer's count and otherwise from the output array (index minus count).
struct Vec3_141064560
{
    float a[3];

    Vec3_141064560 operator*(float f) const
    {
        Vec3_141064560 t;
        t.a[0] = a[0] * f;
        t.a[1] = a[1] * f;
        t.a[2] = a[2] * f;
        return t;
    }
    Vec3_141064560 operator+(const Vec3_141064560& o) const
    {
        Vec3_141064560 t;
        t.a[0] = a[0] + o.a[0];
        t.a[1] = a[1] + o.a[1];
        t.a[2] = a[2] + o.a[2];
        return t;
    }
};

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
    for (unsigned int i = 0; i < nCount; ++i, ++pBlends)
    {
        float fX = 0.0f;
        float fY = 0.0f;
        float fZ = 0.0f;
        for (int j = 0; j < 3; ++j)
        {
            const unsigned int nIndex = pBlends->anIndices[j];
            const float fWeight = pBlends->afWeights[j];
            const Vec3_141064560& tPoint = nIndex < pSource->nCount ? *(const Vec3_141064560*)(pSource->pData + nIndex * pSource->nStride) : pOut[nIndex - pSource->nCount];
            fX = tPoint.a[0] * fWeight + fX;
            fY = tPoint.a[1] * fWeight + fY;
            fZ = tPoint.a[2] * fWeight + fZ;
        }
        Vec3_141064560 tSum;
        tSum.a[0] = fX;
        tSum.a[1] = fY;
        tSum.a[2] = fZ;
        pOut[i] = tSum;
    }
}
