struct TexCoord_140F2FF20
{
    float u;
    float v;
};

struct Corners_140F2FF20
{
    unsigned int aIndex[4];
};

extern const Corners_140F2FF20 g_00000001416CEFE0[];   // 0x00000001416CEFE0
extern TexCoord_140F2FF20 g_0000000141D26B20[];   // 0x0000000141D26B20

struct Stream_140F2FF20
{
    unsigned char* pData;       // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nStride;       // 0x0C
};

struct Quad_140F2FF20
{
    char aPad00[8];
    unsigned char nFlipX;       // 0x08
    unsigned char nFlipY;       // 0x09
    unsigned char nRotate;      // 0x0A
};

// Writes the quad's four corner texture coordinates into every vertex group of the stream, picking the corner
// order from its flip and rotation flags.
// 0x0000000140F2FF20
void sub_0000000140F2FF20(Quad_140F2FF20* pQuad, Stream_140F2FF20* pStream)
{
    unsigned int nStride = pStream->nStride;
    unsigned char* pVertex = pStream->pData;
    unsigned char* pEnd = pVertex + (nStride ? nStride * pStream->nCount : 8);
    const Corners_140F2FF20& tCorners = g_00000001416CEFE0[pQuad->nFlipX + (pQuad->nFlipY + pQuad->nRotate * 2) * 2];
    const TexCoord_140F2FF20& t0 = g_0000000141D26B20[tCorners.aIndex[0]];
    const TexCoord_140F2FF20& t1 = g_0000000141D26B20[tCorners.aIndex[1]];
    const TexCoord_140F2FF20& t2 = g_0000000141D26B20[tCorners.aIndex[2]];
    const TexCoord_140F2FF20& t3 = g_0000000141D26B20[tCorners.aIndex[3]];
    while (pVertex < pEnd)
    {
        float* pOut = reinterpret_cast<float*>(pVertex);
        float u0 = t0.u, v0 = t0.v;
        pOut[0] = u0;
        pOut[1] = v0;
        pOut = reinterpret_cast<float*>(pVertex + nStride);
        float u1 = t1.u, v1 = t1.v;
        pOut[0] = u1;
        pOut[1] = v1;
        pOut = reinterpret_cast<float*>(pVertex + nStride * 2);
        float u2 = t2.u, v2 = t2.v;
        pOut[0] = u2;
        pOut[1] = v2;
        pOut = reinterpret_cast<float*>(pVertex + nStride * 3);
        float u3 = t3.u, v3 = t3.v;
        pOut[0] = u3;
        pOut[1] = v3;
        pVertex += nStride * 4;
    }
}
