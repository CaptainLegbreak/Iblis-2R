struct Vec2_140EABB10
{
    float x;
    float y;
};

extern Vec2_140EABB10 g_0000000141C37900;   // 0x0000000141C37900
extern Vec2_140EABB10 g_0000000141C37908;   // 0x0000000141C37908
extern Vec2_140EABB10 g_0000000141C37910;   // 0x0000000141C37910
extern Vec2_140EABB10 g_0000000141C37918;   // 0x0000000141C37918

// A strided view of vertex data: nCount elements nStride bytes apart (a zero stride means one 8-byte element).
struct Stream_140EABB10
{
    char* pData;                // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nStride;       // 0x0C
};

struct Owner_140EABB10;

// Writes the four corner texture coordinates into every quad (four consecutive vertices) of the stream.
// 0x0000000140EABB10
void sub_0000000140EABB10(Owner_140EABB10* pThis, Stream_140EABB10* pStream)
{
    const unsigned int nStride = pStream->nStride;
    char* pVertex = pStream->pData;
    const unsigned int nSize = nStride ? nStride * pStream->nCount : 8;
    const float fU0 = g_0000000141C37918.x;
    const float fV0 = g_0000000141C37918.y;
    const float fU1 = g_0000000141C37900.x;
    const float fV1 = g_0000000141C37900.y;
    const float fU2 = g_0000000141C37910.x;
    const float fV2 = g_0000000141C37910.y;
    const float fU3 = g_0000000141C37908.x;
    const float fV3 = g_0000000141C37908.y;
    for (char* pEnd = pVertex + nSize; pVertex < pEnd; pVertex += nStride * 4)
    {
        Vec2_140EABB10* pCorner = reinterpret_cast<Vec2_140EABB10*>(pVertex);
        pCorner->x = fU0;
        pCorner->y = fV0;
        pCorner = reinterpret_cast<Vec2_140EABB10*>(pVertex + nStride);
        pCorner->x = fU1;
        pCorner->y = fV1;
        pCorner = reinterpret_cast<Vec2_140EABB10*>(pVertex + nStride * 2);
        pCorner->x = fU2;
        pCorner->y = fV2;
        pCorner = reinterpret_cast<Vec2_140EABB10*>(pVertex + nStride * 3);
        pCorner->x = fU3;
        pCorner->y = fV3;
    }
}
