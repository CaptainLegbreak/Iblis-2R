struct Vec2_140F2FE40
{
    float x;
    float y;
};

extern Vec2_140F2FE40 g_0000000141D26B20;   // 0x0000000141D26B20
extern Vec2_140F2FE40 g_0000000141D26B28;   // 0x0000000141D26B28
extern Vec2_140F2FE40 g_0000000141D26B30;   // 0x0000000141D26B30
extern Vec2_140F2FE40 g_0000000141D26B38;   // 0x0000000141D26B38

// A strided view of vertex data: nCount elements nStride bytes apart (a zero stride means one 8-byte element).
struct Stream_140F2FE40
{
    char* pData;                // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nStride;       // 0x0C
};

struct Owner_140F2FE40;

// Writes the four corner texture coordinates into every quad (four consecutive vertices) of the stream.
// 0x0000000140F2FE40
void sub_0000000140F2FE40(Owner_140F2FE40* pThis, Stream_140F2FE40* pStream)
{
    const unsigned int nStride = pStream->nStride;
    char* pVertex = pStream->pData;
    const unsigned int nSize = nStride ? nStride * pStream->nCount : 8;
    const float fU0 = g_0000000141D26B38.x;
    const float fV0 = g_0000000141D26B38.y;
    const float fU1 = g_0000000141D26B20.x;
    const float fV1 = g_0000000141D26B20.y;
    const float fU2 = g_0000000141D26B30.x;
    const float fV2 = g_0000000141D26B30.y;
    const float fU3 = g_0000000141D26B28.x;
    const float fV3 = g_0000000141D26B28.y;
    for (char* pEnd = pVertex + nSize; pVertex < pEnd; pVertex += nStride * 4)
    {
        Vec2_140F2FE40* pCorner = reinterpret_cast<Vec2_140F2FE40*>(pVertex);
        pCorner->x = fU0;
        pCorner->y = fV0;
        pCorner = reinterpret_cast<Vec2_140F2FE40*>(pVertex + nStride);
        pCorner->x = fU1;
        pCorner->y = fV1;
        pCorner = reinterpret_cast<Vec2_140F2FE40*>(pVertex + nStride * 2);
        pCorner->x = fU2;
        pCorner->y = fV2;
        pCorner = reinterpret_cast<Vec2_140F2FE40*>(pVertex + nStride * 3);
        pCorner->x = fU3;
        pCorner->y = fV3;
    }
}
